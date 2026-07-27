#include "process_copy.h"

int business_cur(char *srcfile, int pronum)
{
    /* 打开源文件, 通过 lseek 获取文件大小 */
    int fd = open(srcfile, O_RDONLY);
    if (fd == -1) {
        perror("open srcfile error");
        exit(-1);
    }
    off_t size = lseek(fd, 0, SEEK_END);
    close(fd);

    /* 计算每个进程负责的字节数 */
    int blocksize;
    if (size % pronum == 0) {
        blocksize = size / pronum;
    } else {
        blocksize = size / pronum + 1;
    }

    return blocksize;
}
