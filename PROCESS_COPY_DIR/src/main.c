#include "process_copy.h"

int main(int argc, char **argv)
{
    int pronum;
    int blocksize;

    /* 检测用户是否传入了进程数量 */
    if (argc < 4) {
        pronum = 5;
    } else {
        pronum = atoi(argv[3]);
    }

    /* 1. 参数校验 */
    Pram_check(argc, argv[1], pronum);

    /* 2. 任务量计算 */
    blocksize = business_cur(argv[1], pronum);
    printf("blocksize = %d\n", blocksize);

    /* 3. 进程创建 */
    process_create(argv[1], argv[2], pronum, blocksize);

    return 0;
}
