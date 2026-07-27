#include "process_copy.h"

int process_create(char *srcfile, char *destfile, int pronum, int blocksize)
{
    int i;
    pid_t pid;

    /* 1. 根据 pronum 数量, 循环创建子进程 */
    for (i = 0; i < pronum; i++) {
        pid = fork();

        if (pid == -1) {
            perror("fork error");
            exit(-1);
        }

        /* 3. 子进程: if (pid == 0) */
        if (pid == 0) {
            /* 子进程使用 lseek 修改文件位置, 跳转文件位置 */
            off_t offset = (off_t)i * blocksize;

            char stroffset[32];
            bzero(stroffset, sizeof(stroffset));
            sprintf(stroffset, "%ld", offset);

            char strblocksize[16];
            bzero(strblocksize, sizeof(strblocksize));
            sprintf(strblocksize, "%d", blocksize);

            /* 每个子进程使用 exec 重新完成拷贝 */
            execl("/home/esrj/PROCESS_COPY_DIR/Mod/copy",
                  "copy", srcfile, destfile, stroffset, strblocksize, NULL);
            perror("execl error");
            exit(-1);
        }
    }

    /* 2. 父进程使用 waitpid 进行回收 */
    for (i = 0; i < pronum; i++) {
        wait(NULL);
    }

    return 0;
}
