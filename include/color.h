#ifndef COLOR_H
#define COLOR_H

// 屏幕尺寸定义
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 480
#define CELL_SIZE 20

// 游戏区域计算
#define GAME_WIDTH (SCREEN_WIDTH / CELL_SIZE)   // 游戏宽度（单元格数）
#define GAME_HEIGHT (SCREEN_HEIGHT / CELL_SIZE) // 游戏高度（单元格数）
#define OFFSET_X 0                              // 游戏区域X偏移
#define OFFSET_Y 0                              // 游戏区域Y偏移

// 基础颜色定义 (ARGB格式)
#define COLOR_BLACK     0x00000000
#define COLOR_WHITE     0xFFFFFFFF
#define COLOR_RED       0xFFFF0000
#define COLOR_GREEN     0xFF00FF00
#define COLOR_BLUE      0xFF0000FF
#define COLOR_YELLOW    0xFFFFFF00
#define COLOR_CYAN      0xFF00FFFF
#define COLOR_MAGENTA   0xFFFF00FF
#define COLOR_GRAY      0x10808080
#define COLOR_DARK_GREEN 0xFF006600
#define COLOR_SNAKE_HEAD 0xFF00FFFF    // 蛇头颜色
#define COLOR_SNAKE_BODY 0xFF00FF00    // 蛇身颜色

// 丛林主题颜色定义
#define COLOR_JUNGLE_DARK    0x0A3D1A    // 深丛林绿
#define COLOR_JUNGLE_MEDIUM  0x1E6B38    // 中丛林绿
#define COLOR_JUNGLE_LIGHT   0x2E8B57    // 浅丛林绿
#define COLOR_TREE_BROWN     0x5D4037    // 树木棕色
#define COLOR_ROCK_DARK      0x4E342E    // 深岩石色
#define COLOR_FLOWER         0xE91E63    // 花朵粉色

#endif