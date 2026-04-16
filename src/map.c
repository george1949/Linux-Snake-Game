#include "snake_game.h"
#include "color.h"

// 地图定义
#define MAP_WIDTH GAME_WIDTH
#define MAP_HEIGHT GAME_HEIGHT

// 地图单元格类型枚举
typedef enum {
    CELL_EMPTY = 0,      // 空地
    CELL_WALL,           // 障碍物（树/石头）
    CELL_DECOR           // 装饰物（无碰撞）
} CellType;

// 地图数据
static CellType game_map[MAP_HEIGHT][MAP_WIDTH];

// 生成丛林主题地图
void generate_jungle_map(void) {
    // 初始化所有单元格为空地
    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            game_map[y][x] = CELL_EMPTY;
        }
    }
    
    // 绘制边界墙
    for(int x = 0; x < MAP_WIDTH; x++) {
        game_map[0][x] = CELL_WALL;            // 上边界
        game_map[MAP_HEIGHT-1][x] = CELL_WALL; // 下边界
    }
    
    for(int y = 0; y < MAP_HEIGHT; y++) {
        game_map[y][0] = CELL_WALL;            // 左边界
        game_map[y][MAP_WIDTH-1] = CELL_WALL;  // 右边界
    }
    
    // 生成障碍物（树和石头）
    
    // 在四个角落生成树丛
    int clusters[][2] = {
        {MAP_WIDTH/4, MAP_HEIGHT/4},      // 左上
        {MAP_WIDTH*3/4, MAP_HEIGHT/4},    // 右上
        {MAP_WIDTH/4, MAP_HEIGHT*3/4},    // 左下
        {MAP_WIDTH*3/4, MAP_HEIGHT*3/4}   // 右下
    };
    
    for(int c = 0; c < 4; c++) {
        int center_x = clusters[c][0];
        int center_y = clusters[c][1];
        
        // 每个树丛3-4棵树
        for(int t = 0; t < 3 + rand() % 2; t++) {
            int x = center_x + (rand() % 5 - 2);
            int y = center_y + (rand() % 5 - 2);
            
            if(x > 1 && x < MAP_WIDTH-1 && y > 1 && y < MAP_HEIGHT-1) {
                game_map[y][x] = CELL_WALL;
            }
        }
    }
    
    // 随机散布石头
    for(int i = 0; i < 6; i++) {
        int x = 3 + rand() % (MAP_WIDTH - 6);
        int y = 3 + rand() % (MAP_HEIGHT - 6);
        
        // 避开中心区域
        int center_dist = abs(x - MAP_WIDTH/2) + abs(y - MAP_HEIGHT/2);
        if(center_dist > 4) {
            game_map[y][x] = CELL_WALL;
        }
    }
    
    // 确保中心区域安全（蛇的起始位置）
    for(int y = MAP_HEIGHT/2 - 2; y <= MAP_HEIGHT/2 + 2; y++) {
        for(int x = MAP_WIDTH/2 - 2; x <= MAP_WIDTH/2 + 2; x++) {
            if(x > 0 && x < MAP_WIDTH-1 && y > 0 && y < MAP_HEIGHT-1) {
                game_map[y][x] = CELL_EMPTY;
            }
        }
    }
    
    // 添加装饰物（草地、花朵）
    int total_cells = MAP_WIDTH * MAP_HEIGHT;
    int decor_count = total_cells / 10; // 10%的单元格有装饰
    
    for(int i = 0; i < decor_count; i++) {
        int x = 2 + rand() % (MAP_WIDTH - 4);
        int y = 2 + rand() % (MAP_HEIGHT - 4);
        
        if(game_map[y][x] == CELL_EMPTY) {
            game_map[y][x] = CELL_DECOR;
        }
    }
    
    printf("Jungle map generated\n");
}

// 绘制地图背景
void draw_map_background(void) {
    // 绘制基础背景（深丛林绿）
    draw_rect(OFFSET_X, OFFSET_Y, 
              GAME_WIDTH * CELL_SIZE, 
              GAME_HEIGHT * CELL_SIZE, 
              COLOR_JUNGLE_DARK);
    
    // 创建纹理效果（固定的数学模式）
    for(int y = 0; y < GAME_HEIGHT; y++) {
        for(int x = 0; x < GAME_WIDTH; x++) {
            // 使用sin/cos创建固定的波状图案
            int pattern = (x * 17 + y * 23) % 64;
            
            if(pattern < 16) {  // 25%的单元格有轻微的高亮
                int screen_x = OFFSET_X + x * CELL_SIZE;
                int screen_y = OFFSET_Y + y * CELL_SIZE;
                
                // 绘制轻微的高亮点
                draw_pixel(screen_x + CELL_SIZE/3, 
                          screen_y + CELL_SIZE/3, 
                          COLOR_JUNGLE_MEDIUM);
                draw_pixel(screen_x + CELL_SIZE*2/3, 
                          screen_y + CELL_SIZE*2/3, 
                          COLOR_JUNGLE_MEDIUM);
            }
        }
    }
}

// 绘制障碍物（树或石头）
void draw_obstacle(int screen_x, int screen_y, int is_tree) {
    // 绘制主体
    draw_rect(screen_x + 1, screen_y + 1, 
              CELL_SIZE - 2, CELL_SIZE - 2, 
              is_tree ? COLOR_TREE_BROWN : COLOR_ROCK_DARK);
    
    // 添加纹理
    if(is_tree) {
        // 树的纹理（垂直线条）
        for(int i = 2; i < CELL_SIZE - 2; i += 2) {
            draw_rect(screen_x + i, screen_y + 2, 1, CELL_SIZE - 4, 0x4E342E);
        }
        
        // 简单的树冠
        draw_rect(screen_x, screen_y, CELL_SIZE, 2, COLOR_JUNGLE_DARK);
        draw_rect(screen_x, screen_y, 2, CELL_SIZE, COLOR_JUNGLE_DARK);
    } else {
        // 石头纹理（斑点）
        for(int i = 0; i < 4; i++) {
            draw_pixel(screen_x + 3 + rand() % (CELL_SIZE - 6),
                      screen_y + 3 + rand() % (CELL_SIZE - 6),
                      0x6D4C41);
        }
    }
}

// 绘制地图
void draw_map(void) {
    // 绘制背景
    draw_map_background();
    
    // 绘制地图单元格
    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            int screen_x = OFFSET_X + x * CELL_SIZE;
            int screen_y = OFFSET_Y + y * CELL_SIZE;
            
            switch(game_map[y][x]) {
                case CELL_WALL:
                    // 绘制障碍物（随机决定是树还是石头）
                    draw_obstacle(screen_x, screen_y, rand() % 2);
                    break;
                    
                case CELL_DECOR:
                    // 绘制装饰物（草地或花朵）
                    if(rand() % 5 == 0) {
                        // 花朵
                        draw_pixel(screen_x + CELL_SIZE/2, 
                                  screen_y + CELL_SIZE/2, 
                                  COLOR_FLOWER);
                    } else {
                        // 草叶
                        draw_pixel(screen_x + rand() % CELL_SIZE,
                                  screen_y + rand() % CELL_SIZE,
                                  COLOR_JUNGLE_LIGHT);
                    }
                    break;
                    
                case CELL_EMPTY:
                default:
                    // 空地，背景已绘制
                    break;
            }
        }
    }
}

// 碰撞检测
int check_collision(int x, int y) {
    // 检查边界
    if(x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) {
        return 1;
    }
    
    // 检查障碍物
    if(game_map[y][x] == CELL_WALL) {
        return 1;
    }
    
    return 0;
}

// 在地图上生成食物
void spawn_food_on_map(Food *food) {
    int attempts = 0;
    
    while(attempts < 50) {
        food->x = 2 + rand() % (MAP_WIDTH - 4);
        food->y = 2 + rand() % (MAP_HEIGHT - 4);
        
        // 检查位置是否可用
        int occupied = 0;
        
        // 检查是否为障碍物
        if(game_map[food->y][food->x] == CELL_WALL) {
            occupied = 1;
        } else {
            // 检查是否在蛇身上
            SnakeNode *current = snake_head;
            while(current != NULL) {
                if(current->x == food->x && current->y == food->y) {
                    occupied = 1;
                    break;
                }
                current = current->next;
            }
        }
        
        if(!occupied) {
            food->active = 1;
            return;
        }
        
        attempts++;
    }
    
    food->active = 0;
    printf("Warning: Food generation failed\n");
}

// 检查位置是否安全（用于蛇的起始位置）
int is_position_safe(int x, int y) {
    // 基础检查
    if(x < 2 || x >= MAP_WIDTH-2 || y < 2 || y >= MAP_HEIGHT-2) {
        return 0;
    }
    
    // 检查是否为障碍物
    if(game_map[y][x] == CELL_WALL) {
        return 0;
    }
    
    // 检查四个方向是否通畅（至少有两个方向可通行）
    int clear_directions = 0;
    if(game_map[y-1][x] != CELL_WALL) clear_directions++; // 上
    if(game_map[y+1][x] != CELL_WALL) clear_directions++; // 下
    if(game_map[y][x-1] != CELL_WALL) clear_directions++; // 左
    if(game_map[y][x+1] != CELL_WALL) clear_directions++; // 右
    
    return clear_directions >= 2;
}

// 初始化地图
void init_map(void) {
    generate_jungle_map();
}