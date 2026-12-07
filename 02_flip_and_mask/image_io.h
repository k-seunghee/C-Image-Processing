#ifndef IMAGE_IO_H
#define IMAGE_IO_H

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <math.h>

/* raw 영상 파일 읽기: 성공 1, 실패 0 */
int load_image(const char *f_name, unsigned char *buf, int length);

/* raw 영상 파일 저장: 성공 1, 실패 0 */
int save_image(const char *f_name, const unsigned char *buf, int length);

#endif
