#include "snake_game.h"
#include "color.h"

// 全局触摸数据
TouchData touch = {0, 0, 0, 0, 0};

// 初始化触摸屏
int init_touchscreen(void) {
    int ts_fd = open("/dev/input/event0", O_RDONLY | O_NONBLOCK);
    if(ts_fd < 0) {
        perror("Failed to open touchscreen");
        return -1;
    }
    printf("Touchscreen initialized\n");
    return ts_fd;
}

// 处理滑动输入
void process_swipe(int dx, int dy) {
    pthread_mutex_lock(&game_mutex);
    
    Direction new_dir = snake_dir;
    
    // 根据滑动方向设置新的蛇移动方向
    if(abs(dx) > abs(dy)) {
        if(dx > 20) {
            new_dir = DIR_RIGHT;
        } else if(dx < -20) {
            new_dir = DIR_LEFT;
        }
    } else {
        if(dy > 20) {
            new_dir = DIR_DOWN;
        } else if(dy < -20) {
            new_dir = DIR_UP;
        }
    }
    
    // 防止蛇反向移动（不能直接掉头）
    if((snake_dir == DIR_UP && new_dir != DIR_DOWN) ||
       (snake_dir == DIR_DOWN && new_dir != DIR_UP) ||
       (snake_dir == DIR_LEFT && new_dir != DIR_RIGHT) ||
       (snake_dir == DIR_RIGHT && new_dir != DIR_LEFT)) {
        snake_dir = new_dir;
    }
    
    pthread_mutex_unlock(&game_mutex);
}

// 输入处理线程函数
void *input_thread_func(void *arg) {
    int ts_fd = init_touchscreen();
    
    while(game_state.isRunning) {
        if(ts_fd >= 0) {
            struct input_event ev;
            ssize_t ret;
            
            while((ret = read(ts_fd, &ev, sizeof(ev))) > 0) {
                if(ev.type == EV_ABS) {
                    // 处理坐标事件
                    if(ev.code == ABS_X) {
                        touch.current_x = ev.value * 800 / 1024;
                    } else if(ev.code == ABS_Y) {
                        touch.current_y = ev.value * 480 / 600;
                    }
                } else if(ev.type == EV_KEY && ev.code == BTN_TOUCH) {
                    if(ev.value == 1) {
                        // 触摸开始
                        touch.start_x = touch.current_x;
                        touch.start_y = touch.current_y;
                        touch.is_touching = 1;

                        // 游戏结束后触摸设置重启标志
                        if(game_state.isGameOver) {
                            game_state.restartRequested = 1;
                        }
                        
                    } else {
                        // 触摸结束
                        if(touch.is_touching) {
                            int dx = touch.current_x - touch.start_x;
                            int dy = touch.current_y - touch.start_y;
                            
                            if(abs(dx) < 30 && abs(dy) < 30) {
                                pthread_mutex_lock(&game_mutex);

                                if(game_state.isGameOver) {
                                    game_state.restartRequested = 1;
                                    printf("GAME OVER\n");
                                } else {
                                    game_state.isPaused = !game_state.isPaused;
                                }
                                pthread_mutex_unlock(&game_mutex);
                            } else {
                                if(!game_state.isPaused && !game_state.isGameOver) {
                                    process_swipe(dx, dy);
                                }
                            }
                        }
                        touch.is_touching = 0;
                    }
                }
            }
        }
        
        usleep(20000);  // 50Hz输入采样率
    }
    
    if(ts_fd >= 0) {
        close(ts_fd);
    }
    
    return NULL;
}