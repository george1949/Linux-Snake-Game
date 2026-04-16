#include "snake_game.h"
#include "color.h"

// 主函数
int main(int argc, char *argv[])
{
    printf("=== Snake Game (Touch Control) ===\n");
    printf("Screen: %dx%d\n", SCREEN_WIDTH, SCREEN_HEIGHT);
    printf("Game Area: %dx%d cells\n", GAME_WIDTH, GAME_HEIGHT);

    // 显示游戏开始菜单
    int menu_result = show_menu();

    // 判断菜单选择结果
    if(menu_result == -1) {
        printf("MENU ERROR\n");
        return -1;
    } else if(menu_result == 2) {
        printf("USER EXIT GAME\n");
        return 0;
    } else if(menu_result != 1) {
        printf("Invalid selection\n");
        return -1;
    }

    // 设置随机数种子
    srand(time(NULL));

    // 初始化互斥锁
    pthread_mutex_init(&game_mutex, NULL);
    
    // 初始化显示设备
    if(init_display() < 0) {
        return -1;
    }
    
    // 初始化游戏状态
    init_game();
    
    // 创建输入处理线程
    pthread_t input_thread;
    pthread_create(&input_thread, NULL, input_thread_func, NULL);
    
    int frame_count = 0;
    while(game_state.isRunning) {
        // 绘制游戏到后台缓冲区
        draw_game();
        
        // 将绘制好的图像复制到显示屏
        swap_buffer();
        
        // 根据游戏速度更新游戏逻辑
        if(!game_state.isPaused && !game_state.isGameOver) {
            if(frame_count % (60 / game_state.speed) == 0) {
                update_game();
            }
        }
        
        // 游戏结束状态处理
        if(game_state.isGameOver) {
            static time_t game_over_time = 0;
            static int timer_started = 0;
            
            // 第一次进入游戏结束状态时，记录时间
            if(!timer_started) {
                game_over_time = time(NULL);
                timer_started = 1;
            }
            
            // 检查触摸重启
            if(game_state.restartRequested) {
                printf("Restarting game...\n");
                cleanup_game();
                init_game();
                game_state.restartRequested = 0;
                timer_started = 0;  // 重置计时器

            }

            // 检查是否超时7秒
            if(time(NULL) - game_over_time >= 7) {
                printf("Auto-exiting after 7 seconds of inactivity\n");
                game_state.isRunning = 0;  // 退出游戏
                timer_started = 0;         // 重置计时器
            }
        }
        
        frame_count++;
        if(frame_count > 1000) frame_count = 0;
        
        usleep(16666); // 控制帧率（约60FPS）
    }
    
    // 游戏结束，清理资源
    game_state.isRunning = 0;
    pthread_join(input_thread, NULL);
    cleanup_game();
    pthread_mutex_destroy(&game_mutex);
    close_display();
    
    printf("Game exited cleanly\n");
    return 0;
}