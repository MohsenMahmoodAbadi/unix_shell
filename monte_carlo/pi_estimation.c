#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <errno.h>

// ساختار برای اشتراک‌گذاری داده بین فرآیندها
typedef struct {
    long points_inside;
    long total_points;
    int process_id;
} ProcessData;

// تابع برای تولید نقطه تصادفی و بررسی داخل دایره
int is_point_inside_circle(double x, double y) {
    return (x * x + y * y) <= 1.0;
}

// تابع محاسبه پی برای هر فرآیند
void calculate_pi_process(ProcessData *data, long points_per_process, int seed_offset) {
    unsigned int seed = time(NULL) ^ (getpid() << 16) ^ seed_offset;
    data->points_inside = 0;
    data->total_points = points_per_process;
    
    for (long i = 0; i < points_per_process; i++) {
        // تولید اعداد تصادفی بین -1 تا 1
        double x = (double)rand_r(&seed) / RAND_MAX * 2.0 - 1.0;
        double y = (double)rand_r(&seed) / RAND_MAX * 2.0 - 1.0;
        
        if (is_point_inside_circle(x, y)) {
            data->points_inside++;
        }
    }
}

// تابع اصلی
int main(int argc, char *argv[]) {
    int num_processes = 4;
    long total_points = 10000000;
    
    // خواندن آرگومان‌های خط فرمان
    if (argc >= 3) {
        num_processes = atoi(argv[1]);
        total_points = atol(argv[2]);
    } else if (argc == 2) {
        num_processes = atoi(argv[1]);
    }
    
    if (num_processes <= 0 || total_points <= 0) {
        printf("Usage: %s <num_processes> <total_points>\n", argv[0]);
        printf("Default: 4 processes, 10,000,000 points\n");
        num_processes = 4;
        total_points = 10000000;
    }
    
    printf("\n=== Monte Carlo Pi Estimation ===\n");
    printf("Number of processes: %d\n", num_processes);
    printf("Total points: %ld\n", total_points);
    printf("Points per process: %ld\n", total_points / num_processes);
    
    // ایجاد حافظه مشترک
    ProcessData *shared_data = mmap(NULL, num_processes * sizeof(ProcessData),
                                   PROT_READ | PROT_WRITE,
                                   MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    
    if (shared_data == MAP_FAILED) {
        perror("mmap failed");
        return 1;
    }
    
    clock_t start_time = clock();
    
    // ایجاد فرآیندهای فرزند
    pid_t pids[num_processes];
    long points_per_process = total_points / num_processes;
    
    for (int i = 0; i < num_processes; i++) {
        pids[i] = fork();
        
        if (pids[i] < 0) {
            perror("fork failed");
            return 1;
        } else if (pids[i] == 0) {
            // فرآیند فرزند
            shared_data[i].process_id = i;
            calculate_pi_process(&shared_data[i], points_per_process, i);
            exit(0);
        }
    }
    
    // انتظار برای تمام فرآیندهای فرزند
    for (int i = 0; i < num_processes; i++) {
        waitpid(pids[i], NULL, 0);
    }
    
    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    
    // جمع‌آوری نتایج
    long total_points_inside = 0;
    long actual_total_points = 0;
    
    printf("\n=== Process Results ===\n");
    for (int i = 0; i < num_processes; i++) {
        printf("Process %d: %ld / %ld points inside circle\n",
               i, shared_data[i].points_inside, shared_data[i].total_points);
        total_points_inside += shared_data[i].points_inside;
        actual_total_points += shared_data[i].total_points;
    }
    
    // محاسبه پی
    double pi_estimate = 4.0 * (double)total_points_inside / actual_total_points;
    double error = fabs(pi_estimate - M_PI);
    double percentage_error = (error / M_PI) * 100.0;
    
    // محاسبه نسبت
    double ratio = (double)total_points_inside / actual_total_points;
    
    printf("\n=== Final Calculation ===\n");
    printf("Total points inside circle: %ld\n", total_points_inside);
    printf("Total points generated: %ld\n", actual_total_points);
    printf("Ratio (inside/total): %.10f\n", ratio);
    printf("Estimated π: %.15f\n", pi_estimate);
    printf("Actual π: %.15f\n", M_PI);
    printf("Absolute error: %.15f\n", error);
    printf("Percentage error: %.10f%%\n", percentage_error);
    printf("Execution time: %.6f seconds\n", elapsed_time);
    
    // تخمین خطا (طبق تئوری Monte Carlo)
    double expected_error = 1.0 / sqrt(actual_total_points);
    printf("Expected error (1/√N): %.10f\n", expected_error);
    
    // نمایش نتیجه گرافیکی
    printf("\n=== Visualization ===\n");
    printf("Points generated per second: %.0f\n", actual_total_points / elapsed_time);
    printf("Processes completed successfully!\n");
    
    // آزادسازی حافظه مشترک
    munmap(shared_data, num_processes * sizeof(ProcessData));
    
    return 0;
}