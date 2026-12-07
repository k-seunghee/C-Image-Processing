/* 실습과제 1-3: 히스토그램(밝기값별 화소 수)을 텍스트로 화면에 출력하기
 * 입력 : c:/sample/lena.raw (256x256, 8bit 흑백)
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main(void) {
	unsigned char img[256][256];
	int count[256] = { 0 };
	FILE *fp;
	int i, j;

	fp = fopen("c:/sample/lena.raw", "rb");
	if (fp == NULL) {
		printf("입력 파일을 열 수 없습니다.\n");
		return 1;
	}
	fread(img, 1, 256 * 256, fp);
	fclose(fp);

	for (i = 0; i < 256; i++)
		for (j = 0; j < 256; j++)
			count[img[i][j]]++;

	for (i = 0; i < 256; i++)
		printf("%d의 빈도수는 %d입니다.\n", i, count[i]);

	return 0;
}
