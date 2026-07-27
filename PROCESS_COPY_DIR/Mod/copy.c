#include "process_copy.h"

int main(int argc, char **argv)
{
    /* 打开源文件, 以只读方式打开 */
    int fdr = open(argv[1], O_RDONLY);
    if (fdr == -1) {
        perror("open srcfile error");
        exit(-1);
    }

    /* 打开目标文件, 写入方式打开, 不存在则创建 */
    int fdw = open(argv[2], O_WRONLY | O_CREAT, 0664);
    if (fdw == -1) {
        perror("open destfile error");
        exit(-1);
    }

    /* 从 argv[3] 中获取偏移位置, argv[4] 中获取块大小 */
    off_t offset = atol(argv[3]);
    int blocksize = atoi(argv[4]);

    /* lseek 设置读写位置 */
    lseek(fdr, offset, SEEK_SET);
    lseek(fdw, offset, SEEK_SET);

    /* 从源文件中读取 blocksize 字节, 写入目标文件 */
    char buf[4096];
    int nread;
    int remaining = blocksize;
    while (remaining > 0) {
        int toread = sizeof(buf) < remaining ? sizeof(buf) : remaining;
        nread = read(fdr, buf, toread);
        if (nread <= 0) break;
        write(fdw, buf, nread);
        remaining -= nread;
    }

    /* 关闭文件 */
    close(fdr);
    close(fdw);

    return 0;
}
