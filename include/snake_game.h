#ifndef SNAKE_GAME_H
#define SNAKE_GAME_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <math.h>
#include <fcntl.h>
#include <linux/input.h>
#include <termios.h>
#include <sys/mman.h>
#include <string.h>
#include <errno.h>

// 方向枚举
typedef enum {
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT,
    DIR_NONE
} Direction;

// 蛇的节点结构
typedef struct SnakeNode {
    int x;
    int y;
    struct SnakeNode *next;
} SnakeNode;

// 食物结构
typedef struct {
    int x;
    int y;
    int active;
} Food;

// 游戏状态结构
typedef struct {
    int isRunning;           // 游戏是否运行
    int isPaused;            // 游戏是否暂停
    int isGameOver;          // 游戏是否结束
    int score;               // 游戏得分
    int speed;               // 游戏速度
    int restartRequested;    // 重启标志位
} GameState;

// 触摸数据结构
typedef struct {
    int start_x;             // 触摸起始X坐标
    int start_y;             // 触摸起始Y坐标
    int current_x;           // 当前触摸X坐标
    int current_y;           // 当前触摸Y坐标
    int is_touching;         // 是否正在触摸
} TouchData;

// 帧缓冲显示结构
typedef struct {
    int fd;                  // 显示设备文件描述符
    int screen_size;         // 屏幕缓冲区大小
    unsigned char *front_buffer;  // 前台缓冲区
    unsigned char *back_buffer;   // 后台缓冲区
} Display;

// 全局变量声明
extern Display display;
extern SnakeNode *snake_head;
extern Direction snake_dir;
extern Food food;
extern GameState game_state;
extern TouchData touch;
extern pthread_mutex_t game_mutex;

// 帧缓冲函数
int init_display(void);                            // 初始化显示设备
void close_display(void);                          // 关闭显示设备
void draw_pixel(int x, int y, unsigned int color); // 绘制单个像素
void draw_rect(int x, int y, int w, int h, unsigned int color); // 绘制矩形
void clear_back_buffer(unsigned int color);        // 清空后台缓冲区
void swap_buffer(void);                            // 交换前后台缓冲区

// 游戏绘图函数
void draw_grid(void);                              // 绘制游戏网格
void draw_snake(void);                             // 绘制蛇
void draw_food(void);                              // 绘制食物
void draw_ui(void);                                // 绘制用户界面
void draw_game_over(void);                         // 绘制游戏结束界面
void draw_pause(void);                             // 绘制暂停界面
void draw_game(void);                              // 绘制完整游戏画面
int show_menu(void);                               // 显示游戏菜单
void show_bmp(char *p);                            // 显示BMP图片

// 字体绘制函数
void draw_char(int x, int y, char ch, unsigned int color, int scale); // 绘制单个字符
void draw_string(int x, int y, const char *str, int color, int scale); // 绘制字符串
void draw_string_centered(int center_x, int y, const char *str, int color, int scale); // 居中绘制字符串

// 游戏逻辑函数
void init_game(void);                              // 初始化游戏
void update_game(void);                            // 更新游戏状态
void spawn_food(void);                             // 生成食物
void cleanup_game(void);                           // 清理游戏资源

// 输入处理函数
int init_touchscreen(void);                        // 初始化触摸屏
void process_swipe(int dx, int dy);                // 处理滑动输入
void *input_thread_func(void *arg);                // 输入线程函数

// 地图函数
void init_map(void);                               // 初始化地图
void draw_map(void);                               // 绘制地图
int check_collision(int x, int y);                 // 检测碰撞
void spawn_food_on_map(Food *food);                // 在地图上生成食物
int is_position_safe(int x, int y);                // 检查位置是否安全

#endif