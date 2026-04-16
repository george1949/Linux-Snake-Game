#include "snake_game.h"
#include "color.h"

// 全局显示变量定义
Display display = {-1, 0, NULL, NULL};

// 初始化显示设备
int init_display(void) {
    // 打开显示屏设备
    display.fd = open("/dev/fb0", O_RDWR);
    if(display.fd < 0) {
        perror("open LCD failure");
        return -1;
    }

    // 计算屏幕缓冲区大小
    display.screen_size = SCREEN_HEIGHT * SCREEN_WIDTH * 4;

    // 内存映射前台缓冲区
    display.front_buffer = mmap(NULL, display.screen_size, PROT_READ | PROT_WRITE, MAP_SHARED, display.fd, 0);
    if(display.front_buffer == MAP_FAILED) {
        perror("open MMAP failure");
        close(display.fd);
        return -1;
    }

    // 分配后台缓冲区
    display.back_buffer = (unsigned char *)malloc(display.screen_size);
    if(display.back_buffer == NULL) {
        perror("malloc failure");
        munmap(display.front_buffer, display.screen_size);
        close(display.fd);
        return -1;
    }

    // 清空缓冲区
    memset(display.front_buffer, 0, display.screen_size);
    memset(display.back_buffer, 0, display.screen_size);

    printf("Display initialized: %dx%d\n", SCREEN_WIDTH, SCREEN_HEIGHT);
    return 0;
}

// 关闭显示设备
void close_display(void) {
    if(display.back_buffer) {
        free(display.back_buffer);
        display.back_buffer = NULL;
    }

    if(display.front_buffer && display.front_buffer != MAP_FAILED) {
        munmap(display.front_buffer, display.screen_size);
        display.front_buffer = NULL;
    }

    if(display.fd >= 0) {
        close(display.fd);
        display.fd = -1;
    }

    printf("Display cleaned up\n");
}

// 绘制单个像素
void draw_pixel(int x, int y, unsigned int color) {
    if(x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) {
        return;
    }

    int pos = (y * SCREEN_WIDTH + x) * 4;
    if(pos >= 0 && pos < display.screen_size - 3) {
        display.back_buffer[pos] = color & 0xFF;
        display.back_buffer[pos + 1] = (color >> 8) & 0xFF;
        display.back_buffer[pos + 2] = (color >> 16) & 0xFF;
        display.back_buffer[pos + 3] = (color >> 24) & 0xFF;
    }
}

// 绘制矩形
void draw_rect(int x, int y, int w, int h, unsigned int color) {
    if(x < 0) {
        w += x;
        x = 0;
    }
    if(y < 0) {
        h += y;
        y = 0;
    }
    if(x + w > SCREEN_WIDTH) {
        w = SCREEN_WIDTH - x;
    }
    if(y + h > SCREEN_HEIGHT) {
        h = SCREEN_HEIGHT - y;
    }
    
    if(w <= 0 || h <= 0) return;
    
    for(int i = 0; i < w; i++) {
        for(int j = 0; j < h; j++) {
            draw_pixel(x + i, y + j, color);
        }
    }
}

// 清空后台缓冲区
void clear_back_buffer(unsigned int color) {
    if(color == COLOR_BLACK) {
        memset(display.back_buffer, 0, display.screen_size);
    } else {
        for(int y = 0; y < SCREEN_HEIGHT; y++) {
            for(int x = 0; x < SCREEN_WIDTH; x++) {
                draw_pixel(x, y, color);
            }
        }
    }
}

// 交换前后台缓冲区
void swap_buffer(void) {
    memcpy(display.front_buffer, display.back_buffer, display.screen_size);
}