#include "process_copy.h"

int Pram_check(int argc, char *srcfile, int pronum)
{
    /* 1. 判断用户执行命令行时, 参数个数不能小于3, 否则报错退出 */
    if (argc < 3) {
        printf("error: 参数数量错误, 需要 源文件 目标文件 [进程数]\n");
        exit(-1);
    }

    /* 2. 检测参数源指定的文件是否存在 */
    if (access(srcfile, F_OK) != 0) {
        printf("error: 源文件 %s 不存在\n", srcfile);
        exit(-1);
    }

    /* 3. 进程数校验: [5, 100] */
    if (pronum < 5 || pronum > 100) {
        printf("error: 进程数 %d 不在 [5, 100] 范围内\n", pronum);
        exit(-1);
    }

    return 0;
}
