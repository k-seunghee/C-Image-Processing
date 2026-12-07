/* 실습과제 1-1: 사용자로부터 밝기 상수를 입력받아 영상 밝게 하기 (오버플로 방지)
 * 입력 : c:/sample/lena.raw (256x256, 8bit 흑백)
 * 출력 : c:/sample/practice.raw
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main(void) {
	unsigned char src[256][256];
	unsigned char dst[256][256];
	FILE *fp_in, *fp_out;
	int i, j, x, temp;

	fp_in = fopen("c:/sample/lena.raw", "rb");
	if (fp_in == NULL) {
		printf("입력 파일을 열 수 없습니다.\n");
		return 1;
	}
	fread(src, 1, 256 * 256, fp_in);

	printf("밝기 상수를 입력하시오: ");
	scanf("%d", &x);

	for (i = 0; i < 256; i++)
		for (j = 0; j < 256; j++) {
			temp = src[i][j] + x;      /* int로 계산해 255 초과 여부를 먼저 확인 */
			if (temp > 255)
				dst[i][j] = 255;
			else if (temp < 0)         /* 음수 상수 입력 시 0 미만 방지 */
				dst[i][j] = 0;
			else
				dst[i][j] = temp;
		}

	fp_out = fopen("c:/sample/practice.raw", "wb");
	fwrite(dst, 1, 256 * 256, fp_out);

	fclose(fp_in);
	fclose(fp_out);
	return 0;
}
