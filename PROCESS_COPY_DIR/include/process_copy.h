#ifndef __PROCESS_COPY_H__
#define __PROCESS_COPY_H__

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

/* 函数声明 */
int Pram_check(int argc, char *srcfile, int pronum);
int business_cur(char *srcfile, int pronum);
int process_create(char *srcfile, char *destfile, int pronum, int blocksize);

#endif
