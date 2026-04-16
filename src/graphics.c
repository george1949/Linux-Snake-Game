#include "snake_game.h"
#include "color.h"

// 全局变量定义
SnakeNode *snake_head = NULL;        // 蛇头指针
Direction snake_dir = DIR_RIGHT;     // 蛇的初始方向
Food food = {0, 0, 0};               // 食物
GameState game_state = {0};          // 游戏状态初始化为0

// 绘制游戏网格（四面墙体）
void draw_grid(void) {
    unsigned int wall_color = 0xFF4488CC;  // 蓝色墙体
    
    // 绘制上墙体
    for(int x = OFFSET_X; x < OFFSET_X + GAME_WIDTH * CELL_SIZE; x++) {
        draw_pixel(x, OFFSET_Y, wall_color);
        draw_pixel(x, OFFSET_Y + 1, wall_color);
    }
    
    // 绘制下墙体
    for(int x = OFFSET_X; x < OFFSET_X + GAME_WIDTH * CELL_SIZE; x++) {
        draw_pixel(x, OFFSET_Y + GAME_HEIGHT * CELL_SIZE - 1, wall_color);
        draw_pixel(x, OFFSET_Y + GAME_HEIGHT * CELL_SIZE - 2, wall_color);
    }
    
    // 绘制左墙体
    for(int y = OFFSET_Y; y < OFFSET_Y + GAME_HEIGHT * CELL_SIZE; y++) {
        draw_pixel(OFFSET_X, y, wall_color);
        draw_pixel(OFFSET_X + 1, y, wall_color);
    }
    
    // 绘制右墙体
    for(int y = OFFSET_Y; y < OFFSET_Y + GAME_HEIGHT * CELL_SIZE; y++) {
        draw_pixel(OFFSET_X + GAME_WIDTH * CELL_SIZE - 1, y, wall_color);
        draw_pixel(OFFSET_X + GAME_WIDTH * CELL_SIZE - 2, y, wall_color);
    }
}

// 绘制蛇
void draw_snake(void) {
    SnakeNode *current = snake_head;
    int is_head = 1;
    
    while(current != NULL) {
        int screen_x = OFFSET_X + current->x * CELL_SIZE;
        int screen_y = OFFSET_Y + current->y * CELL_SIZE;
        
        if(is_head) {
            // 绘制蛇头
            draw_rect(screen_x + 2, screen_y + 2, 
                     CELL_SIZE - 4, CELL_SIZE - 4, COLOR_SNAKE_HEAD);
            
            // 根据方向绘制眼睛
            switch(snake_dir) {
                case DIR_RIGHT:
                    draw_rect(screen_x + CELL_SIZE - 6, screen_y + 5, 3, 3, COLOR_BLACK);
                    draw_rect(screen_x + CELL_SIZE - 6, screen_y + CELL_SIZE - 8, 3, 3, COLOR_BLACK);
                    break;
                case DIR_LEFT:
                    draw_rect(screen_x + 3, screen_y + 5, 3, 3, COLOR_BLACK);
                    draw_rect(screen_x + 3, screen_y + CELL_SIZE - 8, 3, 3, COLOR_BLACK);
                    break;
                case DIR_UP:
                    draw_rect(screen_x + 5, screen_y + 3, 3, 3, COLOR_BLACK);
                    draw_rect(screen_x + CELL_SIZE - 8, screen_y + 3, 3, 3, COLOR_BLACK);
                    break;
                case DIR_DOWN:
                    draw_rect(screen_x + 5, screen_y + CELL_SIZE - 6, 3, 3, COLOR_BLACK);
                    draw_rect(screen_x + CELL_SIZE - 8, screen_y + CELL_SIZE - 6, 3, 3, COLOR_BLACK);
                    break;
                default:
                    break;
            }

            // 绘制蝴蝶结装饰（根据蛇的方向）
            unsigned int bow_color = 0xFF66CC;
            unsigned int bow_center = 0xFF99FF;

            switch(snake_dir) {
                case DIR_RIGHT:
                    // 向右移动：蝴蝶结在头部左侧
                    draw_rect(screen_x - 4, screen_y + 2, 3, 3, bow_color);
                    draw_rect(screen_x - 3, screen_y + 1, 2, 2, bow_color);
                    draw_rect(screen_x - 2, screen_y, 2, 2, bow_color);
                    
                    draw_rect(screen_x + 1, screen_y, 2, 2, bow_color);
                    draw_rect(screen_x + 2, screen_y + 1, 2, 2, bow_color);
                    draw_rect(screen_x + 3, screen_y + 2, 3, 3, bow_color);
                    
                    draw_rect(screen_x, screen_y + 1, 2, 4, bow_center);
                    draw_rect(screen_x - 1, screen_y + 2, 4, 2, bow_center);
                    break;
                    
                case DIR_LEFT:
                    // 向左移动：蝴蝶结在头部右侧
                    draw_rect(screen_x + CELL_SIZE + 1, screen_y + 2, 3, 3, bow_color);
                    draw_rect(screen_x + CELL_SIZE + 2, screen_y + 1, 2, 2, bow_color);
                    draw_rect(screen_x + CELL_SIZE + 3, screen_y, 2, 2, bow_color);
                    
                    draw_rect(screen_x + CELL_SIZE - 3, screen_y, 2, 2, bow_color);
                    draw_rect(screen_x + CELL_SIZE - 2, screen_y + 1, 2, 2, bow_color);
                    draw_rect(screen_x + CELL_SIZE - 1, screen_y + 2, 3, 3, bow_color);
                    
                    draw_rect(screen_x + CELL_SIZE + 1, screen_y + 1, 2, 4, bow_center);
                    draw_rect(screen_x + CELL_SIZE, screen_y + 2, 4, 2, bow_center);
                    break;
                    
                case DIR_UP:
                    // 向上移动：蝴蝶结在头部下方
                    draw_rect(screen_x + 2, screen_y + CELL_SIZE + 1, 3, 3, bow_color);
                    draw_rect(screen_x + 1, screen_y + CELL_SIZE + 2, 2, 2, bow_color);
                    draw_rect(screen_x, screen_y + CELL_SIZE + 3, 2, 2, bow_color);
                    
                    draw_rect(screen_x + CELL_SIZE - 3, screen_y + CELL_SIZE + 3, 2, 2, bow_color);
                    draw_rect(screen_x + CELL_SIZE - 2, screen_y + CELL_SIZE + 2, 2, 2, bow_color);
                    draw_rect(screen_x + CELL_SIZE - 1, screen_y + CELL_SIZE + 1, 3, 3, bow_color);
                    
                    draw_rect(screen_x + 1, screen_y + CELL_SIZE + 1, 4, 2, bow_center);
                    draw_rect(screen_x + 2, screen_y + CELL_SIZE, 2, 4, bow_center);
                    break;
                    
                case DIR_DOWN:
                    // 向下移动：蝴蝶结在头部上方
                    draw_rect(screen_x + 2, screen_y - 4, 3, 3, bow_color);
                    draw_rect(screen_x + 1, screen_y - 3, 2, 2, bow_color);
                    draw_rect(screen_x, screen_y - 2, 2, 2, bow_color);
                    
                    draw_rect(screen_x + CELL_SIZE - 3, screen_y - 2, 2, 2, bow_color);
                    draw_rect(screen_x + CELL_SIZE - 2, screen_y - 3, 2, 2, bow_color);
                    draw_rect(screen_x + CELL_SIZE - 1, screen_y - 4, 3, 3, bow_color);
                    
                    draw_rect(screen_x + 1, screen_y - 3, 4, 2, bow_center);
                    draw_rect(screen_x + 2, screen_y - 4, 2, 4, bow_center);
                    break;
            }

            is_head = 0;
        } else {
            // 绘制蛇身
            draw_rect(screen_x + 3, screen_y + 3, 
                     CELL_SIZE - 6, CELL_SIZE - 6, COLOR_SNAKE_BODY);
            
            // 添加身体斑点纹理
            for(int i = 0; i < CELL_SIZE - 6; i += 4) {
                for(int j = 0; j < CELL_SIZE - 6; j += 4) {
                    draw_pixel(screen_x + 3 + i, screen_y + 3 + j, COLOR_DARK_GREEN);
                }
            }
        }
        
        current = current->next;
    }
}

// 绘制食物
void draw_food(void) {
    if(food.active) {
        int screen_x = OFFSET_X + food.x * CELL_SIZE;
        int screen_y = OFFSET_Y + food.y * CELL_SIZE;
        
        // 绘制食物主体（苹果形状）
        draw_rect(screen_x + 4, screen_y + 4, 
                 CELL_SIZE - 8, CELL_SIZE - 8, COLOR_RED);
        
        // 绘制苹果梗
        draw_rect(screen_x + CELL_SIZE/2 - 1, screen_y + 2, 3, 5, COLOR_DARK_GREEN);
        
        // 绘制高光
        draw_rect(screen_x + 6, screen_y + 6, 4, 4, COLOR_YELLOW);
    }
}

// 绘制用户界面（分数和速度条）
void draw_ui(void) {
    // 绘制分数背景框
    draw_rect(10, 12, 180, 30, COLOR_BLUE);
    
    // 分数方块参数
    int x = 20;
    int y = 15;
    int block_size = 12;
    int max_blocks = 10;
    
    // 计算分数方块数（每10分一个方块）
    int block_count = game_state.score / 10;
    if(block_count > max_blocks) block_count = max_blocks;
    
    // 绘制分数方块
    for(int i = 0; i < block_count; i++) {
        unsigned int color = COLOR_WHITE;
        
        // 第10个方块且分数≥100时变红
        if(i == 9 && game_state.score >= 100) {
            color = COLOR_RED;
        }
        
        draw_rect(x, y, block_size, block_size*2, color);
        
        // 绘制方块边框
        draw_rect(x, y, block_size, 1, COLOR_BLACK);                  // 上边框
        draw_rect(x, y + block_size * 2 - 1, block_size, 1, COLOR_BLACK); // 下边框
        draw_rect(x, y, 1, block_size * 2, COLOR_BLACK);              // 左边框
        draw_rect(x + block_size - 1, y, 1, block_size * 2, COLOR_BLACK); // 右边框
        
        x += block_size + 3;  // 下一个方块位置
    }
    
    // 如果超过100分，显示"+"号
    if(game_state.score > 100) {
        int plus_x = x + 5;
        int plus_y = y + block_size/2 - 1;
        draw_rect(plus_x, plus_y, 6, 2, COLOR_YELLOW);     // 横线
        draw_rect(plus_x + 2, plus_y - 2, 2, 6, COLOR_YELLOW); // 竖线
    }
    
    // 绘制速度条
    int speed_bar_x = SCREEN_WIDTH - 120;
    int speed_bar_y = 15;
    draw_rect(speed_bar_x, speed_bar_y, 100, 10, COLOR_GRAY);
    
    // 计算速度填充长度
    int speed_fill = (game_state.speed - 24) * 10;
    if(speed_fill < 0) speed_fill = 0;
    if(speed_fill > 100) speed_fill = 100;
    draw_rect(speed_bar_x, speed_bar_y, speed_fill, 10, COLOR_GREEN);
}

// 绘制游戏结束界面
void draw_game_over(void) {
    // 创建屏幕覆盖层（变暗效果）
    for(int y = 0; y < SCREEN_HEIGHT; y++) {
        for(int x = 0; x < SCREEN_WIDTH; x++) {
            int pos = (y * SCREEN_WIDTH + x) * 4;
            if(pos < display.screen_size - 3) {
                unsigned char b = display.back_buffer[pos];
                unsigned char g = display.back_buffer[pos + 1];
                unsigned char r = display.back_buffer[pos + 2];
                
                // 变暗效果（减半亮度）
                r = r / 2;
                g = g / 2;
                b = b / 2;
                
                display.back_buffer[pos] = b;
                display.back_buffer[pos + 1] = g;
                display.back_buffer[pos + 2] = r;
            }
        }
    }
    
    // 绘制游戏结束框
    int box_x = SCREEN_WIDTH / 4;
    int box_y = SCREEN_HEIGHT / 3;
    int box_w = SCREEN_WIDTH / 2;
    int box_h = SCREEN_HEIGHT / 6;
    
    draw_rect(box_x, box_y, box_w, box_h, COLOR_BLACK);
    draw_rect(box_x + 2, box_y + 2, box_w - 4, box_h - 4, COLOR_RED);
    
    // 绘制黄色边框
    for(int i = 0; i < 5; i++) {
        draw_rect(box_x + i, box_y + i, 1, box_h - 2*i, COLOR_YELLOW);
        draw_rect(box_x + box_w - i - 1, box_y + i, 1, box_h - 2*i, COLOR_YELLOW);
        draw_rect(box_x + i, box_y + i, box_w - 2*i, 1, COLOR_YELLOW);
        draw_rect(box_x + i, box_y + box_h - i - 1, box_w - 2*i, 1, COLOR_YELLOW);
    }
    
    // 使用字模绘制 "GAME OVER"
    int scale = 3;
    int char_width = 8 * scale;
    int char_spacing = 1;
    int total_width = 9 * (char_width + char_spacing) - char_spacing;
    
    // 计算居中位置
    int text_start_x = box_x + (box_w - total_width) / 2;
    int text_start_y = box_y + (box_h - 8 * scale) / 2;
    
    // 绘制 "GAME"
    draw_string(text_start_x, text_start_y, "GAME", COLOR_WHITE, scale);
    
    // 绘制 "OVER"
    int over_start_x = text_start_x + (char_width + char_spacing) * 5;
    draw_string(over_start_x, text_start_y, "OVER", COLOR_WHITE, scale);
    
    // 绘制重启提示背景
    int tip_x = box_x + 20;
    int tip_y = box_y + box_h + 20;
    draw_rect(tip_x, tip_y, box_w - 40, 30, COLOR_BLUE);

    // 绘制闪烁的重启提示文字
    static int blink_counter = 0;
    blink_counter++;
    
    int hint_scale = 2;
    int hint_char_width = 8 * hint_scale;
    int hint_char_spacing = 1;
    const char *hint_text = "TOUCH TO RESTART";
    int hint_text_length = strlen(hint_text);
    int hint_text_width = hint_text_length * (hint_char_width + hint_char_spacing) - hint_char_spacing;
    
    // 计算居中位置
    int hint_box_width = box_w - 40;
    int hint_x = tip_x + (hint_box_width - hint_text_width) / 2;
    int hint_y = tip_y + (30 - 8 * hint_scale) / 2;

    // 添加提示闪烁
    if((blink_counter / 10) % 2 == 0) {
        draw_string(hint_x, hint_y, hint_text, COLOR_YELLOW, hint_scale);
    }

    // 打印本次游戏分数
    char score_msg[50];
    snprintf(score_msg, sizeof(score_msg), "Final Score: %d", game_state.score);
    draw_string_centered(SCREEN_WIDTH/2, SCREEN_HEIGHT - 100, score_msg, COLOR_YELLOW, 2);
}

// 绘制暂停界面
void draw_pause(void) {
    // 创建屏幕覆盖层（蓝色调）
    for(int y = 0; y < SCREEN_HEIGHT; y++) {
        for(int x = 0; x < SCREEN_WIDTH; x++) {
            int pos = (y * SCREEN_WIDTH + x) * 4;
            if(pos < display.screen_size - 3) {
                unsigned char b = display.back_buffer[pos];
                unsigned char g = display.back_buffer[pos + 1];
                unsigned char r = display.back_buffer[pos + 2];
                
                // 添加蓝色调效果
                r = r * 7 / 10;
                g = g * 7 / 10;
                b = (b * 7 / 10) + (0xFF * 3 / 10);
                
                display.back_buffer[pos] = b;
                display.back_buffer[pos + 1] = g;
                display.back_buffer[pos + 2] = r;
            }
        }
    }
    
    // 绘制暂停符号（两个竖条）
    int center_x = SCREEN_WIDTH / 2;
    int center_y = SCREEN_HEIGHT / 2;
    
    draw_rect(center_x - 30, center_y - 40, 20, 80, COLOR_WHITE);
    draw_rect(center_x + 10, center_y - 40, 20, 80, COLOR_WHITE);
}

// 绘制完整游戏画面
void draw_game(void) {
    // 清空后台缓冲区
    clear_back_buffer(COLOR_BLACK);
    
    // 按顺序绘制游戏元素
    draw_map();     // 绘制地图
    draw_snake();   // 绘制蛇
    draw_food();    // 绘制食物
    draw_ui();      // 绘制用户界面
    
    // 绘制游戏状态覆盖层
    if(game_state.isGameOver) {
        draw_game_over();  // 游戏结束界面
    } else if(game_state.isPaused) {
        draw_pause();      // 暂停界面
    }
}