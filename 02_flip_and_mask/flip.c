/* 영상 반전: 상하 / 좌우 / 상하+좌우
 * 입력 : c:/sample/lena.raw (256x256, 8bit 흑백)
 * 출력 : c:/sample/flip_v.raw (상하), flip_h.raw (좌우), flip_vh.raw (상하+좌우)
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void) {
	unsigned char src[256][256];
	unsigned char flip_v[256][256];
	unsigned char flip_h[256][256];
	unsigned char flip_vh[256][256];
	FILE *fp_in, *fp_v, *fp_h, *fp_vh;
	int i, j;

	fp_in = fopen("c:/sample/lena.raw", "rb");
	if (fp_in == NULL) {
		printf("입력 파일을 열 수 없습니다.\n");
		return 1;
	}
	fread(src, 1, 256 * 256, fp_in);

	/* 배열 인덱스는 0~255이므로 반대편 좌표는 255 - i 이다. */
	for (i = 0; i < 256; i++)
		for (j = 0; j < 256; j++)
			flip_v[i][j] = src[255 - i][j];

	for (i = 0; i < 256; i++)
		for (j = 0; j < 256; j++)
			flip_h[i][j] = src[i][255 - j];

	for (i = 0; i < 256; i++)
		for (j = 0; j < 256; j++)
			flip_vh[i][j] = src[255 - i][255 - j];

	fp_v = fopen("c:/sample/flip_v.raw", "wb");
	fwrite(flip_v, 1, 256 * 256, fp_v);

	fp_h = fopen("c:/sample/flip_h.raw", "wb");
	fwrite(flip_h, 1, 256 * 256, fp_h);

	fp_vh = fopen("c:/sample/flip_vh.raw", "wb");
	fwrite(flip_vh, 1, 256 * 256, fp_vh);

	fclose(fp_in);
	fclose(fp_v);
	fclose(fp_h);
	fclose(fp_vh);
	return 0;
}
