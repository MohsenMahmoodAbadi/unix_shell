#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define SIZE 9
#define SUBGRID_SIZE 3
#define NUM_THREADS 27  // 9 ردیف + 9 ستون + 9 زیرشبکه

// ساختار برای ارسال پارامتر به thread
typedef struct {
    int row;
    int column;
    int thread_id;
} parameters;

// پازل سودوکو (می‌تواند از فایل خوانده شود)
int sudoku[SIZE][SIZE] = {
    {6, 2, 4, 5, 3, 9, 1, 8, 7},
    {5, 1, 9, 7, 2, 8, 6, 3, 4},
    {8, 3, 7, 6, 1, 4, 2, 9, 5},
    {1, 4, 3, 8, 6, 5, 7, 2, 9},
    {9, 5, 8, 2, 4, 7, 3, 6, 1},
    {7, 6, 2, 3, 9, 1, 4, 5, 8},
    {3, 7, 1, 9, 5, 6, 8, 4, 2},
    {4, 9, 6, 1, 8, 2, 5, 7, 3},
    {2, 8, 5, 4, 7, 3, 9, 1, 6}
};

// آرایه برای ذخیره نتایج
int valid[NUM_THREADS] = {0};

// Mutex برای همگام‌سازی
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// تابع بررسی ردیف
void *check_row(void *param) {
    parameters *data = (parameters *)param;
    int row = data->row;
    int id = data->thread_id;
    
    int found[SIZE + 1] = {0};
    
    for (int col = 0; col < SIZE; col++) {
        int num = sudoku[row][col];
        
        if (num < 1 || num > SIZE) {
            valid[id] = 0;
            pthread_exit(NULL);
        }
        
        if (found[num]) {
            valid[id] = 0;
            pthread_exit(NULL);
        }
        
        found[num] = 1;
    }
    
    valid[id] = 1;
    pthread_exit(NULL);
}

// تابع بررسی ستون
void *check_column(void *param) {
    parameters *data = (parameters *)param;
    int col = data->column;
    int id = data->thread_id;
    
    int found[SIZE + 1] = {0};
    
    for (int row = 0; row < SIZE; row++) {
        int num = sudoku[row][col];
        
        if (num < 1 || num > SIZE) {
            valid[id] = 0;
            pthread_exit(NULL);
        }
        
        if (found[num]) {
            valid[id] = 0;
            pthread_exit(NULL);
        }
        
        found[num] = 1;
    }
    
    valid[id] = 1;
    pthread_exit(NULL);
}

// تابع بررسی زیرشبکه 3x3
void *check_subgrid(void *param) {
    parameters *data = (parameters *)param;
    int start_row = data->row;
    int start_col = data->column;
    int id = data->thread_id;
    
    int found[SIZE + 1] = {0};
    
    for (int i = start_row; i < start_row + SUBGRID_SIZE; i++) {
        for (int j = start_col; j < start_col + SUBGRID_SIZE; j++) {
            int num = sudoku[i][j];
            
            if (num < 1 || num > SIZE) {
                valid[id] = 0;
                pthread_exit(NULL);
            }
            
            if (found[num]) {
                valid[id] = 0;
                pthread_exit(NULL);
            }
            
            found[num] = 1;
        }
    }
    
    valid[id] = 1;
    pthread_exit(NULL);
}

// تابع نمایش پازل
void print_sudoku() {
    printf("\n=== Sudoku Puzzle ===\n");
    for (int i = 0; i < SIZE; i++) {
        if (i % 3 == 0 && i != 0) {
            printf("------+-------+------\n");
        }
        for (int j = 0; j < SIZE; j++) {
            if (j % 3 == 0 && j != 0) {
                printf("| ");
            }
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
    printf("====================\n\n");
}

// تابع اصلی
int main() {
    pthread_t threads[NUM_THREADS];
    parameters *data[NUM_THREADS];
    int thread_index = 0;
    
    printf("Starting Parallel Sudoku Validator...\n");
    print_sudoku();
    
    clock_t start_time = clock();
    
    // ایجاد thread برای بررسی ردیف‌ها
    for (int i = 0; i < SIZE; i++) {
        data[thread_index] = (parameters *)malloc(sizeof(parameters));
        data[thread_index]->row = i;
        data[thread_index]->column = 0;
        data[thread_index]->thread_id = thread_index;
        
        pthread_create(&threads[thread_index], NULL, check_row, data[thread_index]);
        thread_index++;
    }
    
    // ایجاد thread برای بررسی ستون‌ها
    for (int i = 0; i < SIZE; i++) {
        data[thread_index] = (parameters *)malloc(sizeof(parameters));
        data[thread_index]->row = 0;
        data[thread_index]->column = i;
        data[thread_index]->thread_id = thread_index;
        
        pthread_create(&threads[thread_index], NULL, check_column, data[thread_index]);
        thread_index++;
    }
    
    // ایجاد thread برای بررسی زیرشبکه‌ها
    for (int i = 0; i < SIZE; i += SUBGRID_SIZE) {
        for (int j = 0; j < SIZE; j += SUBGRID_SIZE) {
            data[thread_index] = (parameters *)malloc(sizeof(parameters));
            data[thread_index]->row = i;
            data[thread_index]->column = j;
            data[thread_index]->thread_id = thread_index;
            
            pthread_create(&threads[thread_index], NULL, check_subgrid, data[thread_index]);
            thread_index++;
        }
    }
    
    // انتظار برای تمام threadها
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    
    // بررسی نتایج
    int all_valid = 1;
    printf("\n=== Validation Results ===\n");
    
    for (int i = 0; i < NUM_THREADS; i++) {
        if (i < 9) {
            printf("Row %d: %s\n", i + 1, valid[i] ? "✅ Valid" : "❌ Invalid");
        } else if (i < 18) {
            printf("Column %d: %s\n", (i % 9) + 1, valid[i] ? "✅ Valid" : "❌ Invalid");
        } else {
            int subgrid_num = i - 18 + 1;
            printf("Subgrid %d: %s\n", subgrid_num, valid[i] ? "✅ Valid" : "❌ Invalid");
        }
        
        if (!valid[i]) {
            all_valid = 0;
        }
    }
    
    // نمایش نتیجه نهایی
    printf("\n=== Final Result ===\n");
    if (all_valid) {
        printf("🎉 The Sudoku puzzle is VALID!\n");
    } else {
        printf("❌ The Sudoku puzzle is INVALID!\n");
    }
    printf("Validation time: %.6f seconds\n", elapsed_time);
    
    // آزادسازی حافظه
    for (int i = 0; i < NUM_THREADS; i++) {
        free(data[i]);
    }
    
    pthread_mutex_destroy(&mutex);
    
    return all_valid ? 0 : 1;
}