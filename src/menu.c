#include "snake_game.h"
#include "color.h"

#define TOUCH_DEVICE "/dev/input/event0"
#define SWIPE_THRESHOLD 50     // 滑动检测阈值
#define MIN_SWIPE_DISTANCE 30  // 最小滑动距离

// 显示BMP图片
void show_bmp(char *pname)
{
    // 打开LCD显示设备
    int lcd_fd = open("/dev/fb0", O_RDWR);
    if(lcd_fd < 0)
    {
        perror("LCD open failure");
        return;
    }

    // 打开BMP图片文件
    int bmp_fd = open(pname, O_RDWR);
    if(bmp_fd < 0)
    {
        perror("BMP open failure");
        return;
    }

    // 跳过BMP文件头（54字节）
    lseek(bmp_fd, 54, SEEK_SET);

    // 读取图片数据
    unsigned char bmp_buf[SCREEN_HEIGHT * SCREEN_WIDTH * 3];
    int bmp_read = read(bmp_fd, bmp_buf, SCREEN_HEIGHT * SCREEN_WIDTH * 3);
    if(bmp_read != SCREEN_HEIGHT * SCREEN_WIDTH * 3)
    {
        perror("read BMP failure");
        return;
    }

    // 内存映射LCD缓冲区
    int *p = mmap(NULL, SCREEN_HEIGHT * SCREEN_WIDTH * 4, PROT_READ | PROT_WRITE, MAP_SHARED, lcd_fd, 0);
    if(p == MAP_FAILED)
    {
        perror("MMAP open failure");
        close(lcd_fd);
        close(bmp_fd);
        return;
    }
    
    // 将BGR格式转换为RGB并显示
    for(int y = 0; y < SCREEN_HEIGHT; y++)
    {
        for(int x = 0; x < SCREEN_WIDTH; x++)
        {
            // 将图片显示倒转回来
            int bmp_index = SCREEN_HEIGHT - y - 1;
            int bmp_color = (bmp_index * SCREEN_WIDTH + x) * 3;
            
            // 获取颜色（BMP是BGR格式）
            unsigned char blue = bmp_buf[bmp_color];
            unsigned char green = bmp_buf[bmp_color + 1];
            unsigned char red = bmp_buf[bmp_color + 2];
            
            // 计算LCD缓冲区位置
            int lcd_color = (y * SCREEN_WIDTH + x);
            p[lcd_color] = blue | (green << 8) | (red << 16);
        }
    }

    // 清理资源
    munmap(p, SCREEN_HEIGHT * SCREEN_WIDTH * 4);
    close(lcd_fd);
    close(bmp_fd);
}

// 显示游戏菜单
int show_menu(void)
{
    int touch_fd = -1;
    int choice = 0;  // 0:等待选择, 1:开始游戏, 2:退出游戏
    int start_x = 0, start_y = 0;
    int current_x = 0, current_y = 0;
    int is_touching = 0;
    time_t timeout_start = time(NULL);
    
    printf("=== SNAKE GAME MENU ===\n");
    printf("HELP:\n");
    printf("  RIGHT TO LEFT -> START GAME\n");
    printf("  DOWN TO UP -> EXIT GAME\n");

    // 显示菜单背景图片
    show_bmp("/admin/photo/game_menu.bmp");
    
    // 打开触摸屏设备
    touch_fd = open(TOUCH_DEVICE, O_RDONLY | O_NONBLOCK);
    if(touch_fd < 0)
    {
        perror("open touch failure\n");
        printf("LOGING...\n");
        sleep(3);
        return 1;  // 默认开始游戏
    }
    
    // 主循环：监听触摸事件
    while(choice == 0)
    {
        struct input_event ev;
        ssize_t bytes_read;
        
        // 读取触摸事件
        while((bytes_read = read(touch_fd, &ev, sizeof(ev))) > 0)
        {
            if(ev.type == EV_ABS)
            {
                // 处理坐标事件
                if(ev.code == ABS_X)
                {
                    current_x = ev.value * 800 / 1024;  // 坐标转换
                }
                else if(ev.code == ABS_Y)
                {
                    current_y = ev.value * 480 / 600;   // 坐标转换
                }
            }
            else if(ev.type == EV_KEY && ev.code == BTN_TOUCH)
            {
                if(ev.value == 1)
                {
                    // 触摸开始
                    start_x = current_x;
                    start_y = current_y;
                    is_touching = 1;
                    timeout_start = time(NULL);  // 重置超时计时
                }
                else if(ev.value == 0)
                {
                    // 触摸结束
                    if(is_touching)
                    {
                        int dx = current_x - start_x;
                        int dy = current_y - start_y;
                        
                        // 检测滑动方向
                        if(abs(dx) > MIN_SWIPE_DISTANCE || abs(dy) > MIN_SWIPE_DISTANCE)
                        {
                            // 从右向左滑动 -> 开始游戏
                            if(dx < -SWIPE_THRESHOLD && abs(dx) > abs(dy))
                            {
                                choice = 1;
                                break;
                            }
                            // 从下向上滑动 -> 退出游戏
                            else if(dy < -SWIPE_THRESHOLD && abs(dy) > abs(dx))
                            {
                                choice = 2;
                                break;
                            }
                        }
                        is_touching = 0;
                    }
                }
            }
        }
        
        // 错误处理
        if(bytes_read < 0 && errno != EAGAIN)
        {
            perror("read touch failure");
            break;
        }
        
        // 超时检查（10秒无操作自动开始游戏）
        if(time(NULL) - timeout_start > 10)
        {
            choice = 1;
            break;
        }
        
        // 短暂休眠，避免CPU占用过高
        usleep(10000);  // 10ms
    }
    
    // 关闭触摸屏设备
    if(touch_fd >= 0)
    {
        close(touch_fd);
    }
    
    return choice;
}