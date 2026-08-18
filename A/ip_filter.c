#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define LINE_MAX 256

// ========== bufferA：线程1 → 线程2 ==========
char bufferA[LINE_MAX];
int a_has_data = 0;
pthread_mutex_t mutexA = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condA = PTHREAD_COND_INITIALIZER;

// ========== bufferB：线程2 → 线程3 ==========
char bufferB[LINE_MAX];
int b_has_data = 0;
pthread_mutex_t mutexB = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condB = PTHREAD_COND_INITIALIZER;

// 全局标记：文件读取完毕
int eof_flag = 0;

// 线程1：读取ip.log，写入bufferA
void *thread_read(void *arg)
{
    FILE *fp = fopen("ip.log", "r");
    if (!fp)
    {
        perror("open ip.log fail");
        pthread_exit(NULL);
    }
    char line[LINE_MAX];

    while (fgets(line, LINE_MAX, fp) != NULL)
    {
        pthread_mutex_lock(&mutexA);
        // 等待bufferA为空（单缓冲，写完一行等线程2取走）
        while (a_has_data)
        {
            pthread_cond_wait(&condA, &mutexA);
        }
        strncpy(bufferA, line, LINE_MAX);
        a_has_data = 1;
        pthread_cond_signal(&condA); // 唤醒线程2
        pthread_mutex_unlock(&mutexA);
    }

    // 文件读完
    pthread_mutex_lock(&mutexA);
    eof_flag = 1;
    pthread_cond_signal(&condA);
    pthread_mutex_unlock(&mutexA);

    fclose(fp);
    pthread_exit(NULL);
}

// 线程2：从bufferA取数据，筛选上海IP，符合则写入bufferB
void *thread_filter(void *arg)
{
    char line[LINE_MAX];
    while (1)
    {
        pthread_mutex_lock(&mutexA);
        // 等待bufferA有数据 或者 文件结束
        while (!a_has_data && !eof_flag)
        {
            pthread_cond_wait(&condA, &mutexA);
        }
        // 退出条件：无数据且文件读完
        if (!a_has_data && eof_flag)
        {
            pthread_mutex_unlock(&mutexA);
            break;
        }
        // 取出bufferA数据
        strncpy(line, bufferA, LINE_MAX);
        a_has_data = 0;
        pthread_cond_signal(&condA); // 唤醒线程1继续读下一行
        pthread_mutex_unlock(&mutexA);

        // 判断是否是上海IP
        if (strstr(line, "[上海]"))
        {
            pthread_mutex_lock(&mutexB);
            while (b_has_data)
            {
                pthread_cond_wait(&condB, &mutexB);
            }
            strncpy(bufferB, line, LINE_MAX);
            b_has_data = 1;
            pthread_cond_signal(&condB); // 唤醒线程3
            pthread_mutex_unlock(&mutexB);
        }
        // 非上海IP直接丢弃，不进bufferB
    }

    // 通知线程3：筛选任务结束
    pthread_mutex_lock(&mutexB);
    eof_flag = 1;
    pthread_cond_signal(&condB);
    pthread_mutex_unlock(&mutexB);

    pthread_exit(NULL);
}

// 线程3：读取bufferB，写入result.log
void *thread_write(void *arg)
{
    FILE *fp = fopen("result.log", "w");
    if (!fp)
    {
        perror("open result.log fail");
        pthread_exit(NULL);
    }
    char line[LINE_MAX];

    while (1)
    {
        pthread_mutex_lock(&mutexB);
        while (!b_has_data && !eof_flag)
        {
            pthread_cond_wait(&condB, &mutexB);
        }
        if (!b_has_data && eof_flag)
        {
            pthread_mutex_unlock(&mutexB);
            break;
        }
        strncpy(line, bufferB, LINE_MAX);
        b_has_data = 0;
        pthread_cond_signal(&condB);
        pthread_mutex_unlock(&mutexB);

        fputs(line, fp);
    }

    fclose(fp);
    pthread_exit(NULL);
}

int main()
{
    pthread_t t1, t2, t3;
    pthread_create(&t1, NULL, thread_read, NULL);
    pthread_create(&t2, NULL, thread_filter, NULL);
    pthread_create(&t3, NULL, thread_write, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    pthread_mutex_destroy(&mutexA);
    pthread_mutex_destroy(&mutexB);
    pthread_cond_destroy(&condA);
    pthread_cond_destroy(&condB);
    return 0;
}
