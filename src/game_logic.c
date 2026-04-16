#include "snake_game.h"
#include "color.h"

// 游戏互斥锁
pthread_mutex_t game_mutex;

// 初始化游戏
void init_game(void) {
    // 清理旧的蛇身
    while(snake_head != NULL) {
        SnakeNode *temp = snake_head;
        snake_head = snake_head->next;
        free(temp);
    }
    
    // 先初始化地图
    init_map();
    
    // 创建蛇头
    snake_head = malloc(sizeof(SnakeNode));
    
    // 寻找安全的起始位置
    int center_x = GAME_WIDTH / 2;
    int center_y = GAME_HEIGHT / 2;
    
    // 检查中心位置是否安全
    if(!is_position_safe(center_x, center_y) || 
       !is_position_safe(center_x - 1, center_y) || 
       !is_position_safe(center_x - 2, center_y)) {
        // 如果不安全，稍微调整位置
        for(int offset = 1; offset < 5; offset++) {
            if(is_position_safe(center_x + offset, center_y) && 
               is_position_safe(center_x + offset - 1, center_y) && 
               is_position_safe(center_x + offset - 2, center_y)) {
                center_x += offset;
                break;
            }
            if(is_position_safe(center_x - offset, center_y) && 
               is_position_safe(center_x - offset - 1, center_y) && 
               is_position_safe(center_x - offset - 2, center_y)) {
                center_x -= offset;
                break;
            }
        }
    }
    
    snake_head->x = center_x;
    snake_head->y = center_y;
    
    // 创建第二个节点
    SnakeNode *second = malloc(sizeof(SnakeNode));
    second->x = snake_head->x - 1;
    second->y = snake_head->y;
    snake_head->next = second;
    
    // 创建第三个节点
    SnakeNode *third = malloc(sizeof(SnakeNode));
    third->x = second->x - 1;
    third->y = second->y;
    second->next = third;
    third->next = NULL;
    
    // 初始化游戏状态
    snake_dir = DIR_RIGHT;
    food.active = 0;
    
    game_state.isRunning = 1;
    game_state.isPaused = 0;
    game_state.isGameOver = 0;
    game_state.score = 0;
    game_state.speed = 25;
    
    // 在地图上生成食物
    spawn_food_on_map(&food);
    
    printf("Game initialization finished\n");
}

// 生成食物
void spawn_food(void) {
    spawn_food_on_map(&food);
}

// 更新游戏状态
void update_game(void) {
    if(game_state.isPaused || game_state.isGameOver) {
        return;
    }
    
    pthread_mutex_lock(&game_mutex);
    
    // 创建新的蛇头节点
    SnakeNode *new_head = malloc(sizeof(SnakeNode));
    new_head->x = snake_head->x;
    new_head->y = snake_head->y;
    
    // 根据当前方向移动蛇头
    switch(snake_dir) {
        case DIR_UP:    new_head->y--; break;
        case DIR_DOWN:  new_head->y++; break;
        case DIR_LEFT:  new_head->x--; break;
        case DIR_RIGHT: new_head->x++; break;
        default: break;
    }
    
    // 检测碰撞（使用地图的碰撞检测）
    if(check_collision(new_head->x, new_head->y)) {
        game_state.isGameOver = 1;
        free(new_head);
        pthread_mutex_unlock(&game_mutex);
        return;
    }
    
    // 检查是否吃到食物
    int ate_food = 0;
    if(new_head->x == food.x && new_head->y == food.y) {
        ate_food = 1;
        game_state.score += 10;
        
        // 每10分增加一次速度（最多到20）
        if(game_state.score % 10 == 0 && game_state.speed < 50) {
            game_state.speed++;
        }
    }
    
    // 检查是否撞到自己
    SnakeNode *current = snake_head;
    while(current != NULL) {
        if(current->x == new_head->x && current->y == new_head->y) {
            game_state.isGameOver = 1;
            free(new_head);
            pthread_mutex_unlock(&game_mutex);
            return;
        }
        current = current->next;
    }
    
    // 将新蛇头插入链表
    new_head->next = snake_head;
    snake_head = new_head;
    
    // 如果没有吃到食物，移除蛇尾
    if(!ate_food) {
        SnakeNode *prev = NULL;
        SnakeNode *last = snake_head;
        
        while(last->next != NULL) {
            prev = last;
            last = last->next;
        }
        
        if(prev != NULL) {
            prev->next = NULL;
        }
        free(last);
    } else {
        // 吃到食物，生成新食物
        food.active = 0;
        spawn_food();
    }
    
    pthread_mutex_unlock(&game_mutex);
}

// 清理游戏资源
void cleanup_game(void) {
    while(snake_head != NULL) {
        SnakeNode *temp = snake_head;
        snake_head = snake_head->next;
        free(temp);
    }
}