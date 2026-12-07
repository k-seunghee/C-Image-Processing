/* 실습과제 1-4: 히스토그램을 영상(막대 그래프)으로 출력하기
 * 입력 : c:/sample/lena.raw (256x256, 8bit 흑백)
 * 출력 : c:/sample/histogram.raw
 * 밝기값 i의 막대 길이 = count[i] (영상 폭 256을 넘으면 256으로 제한)
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main(void) {
	unsigned char img[256][256];
	unsigned char histogram[256][256];
	unsigned char graph[256][256];
	int count[256] = { 0 };
	int i, j, len;
	FILE *fp_in, *fp_out;

	fp_in = fopen("c:/sample/lena.raw", "rb");
	if (fp_in == NULL) {
		printf("입력 파일을 열 수 없습니다.\n");
		return 1;
	}
	fread(img, 1, 256 * 256, fp_in);

	for (i = 0; i < 256; i++)
		for (j = 0; j < 256; j++)
			count[img[i][j]]++;

	/* 배경 흰색 */
	for (i = 0; i < 256; i++)
		for (j = 0; j < 256; j++)
			histogram[i][j] = 255;

	/* 막대 그리기: 빈도가 256보다 크면 배열 범위를 넘으므로 256으로 제한 */
	for (i = 0; i < 256; i++) {
		len = (count[i] > 256) ? 256 : count[i];
		for (j = 0; j < len; j++)
			histogram[i][j] = 0;
	}

	/* 좌우를 뒤집어 막대가 오른쪽에서 자라도록 저장 */
	for (i = 0; i < 256; i++)
		for (j = 0; j < 256; j++)
			graph[i][j] = histogram[i][255 - j];

	fp_out = fopen("c:/sample/histogram.raw", "wb");
	fwrite(graph, 1, 256 * 256, fp_out);

	fclose(fp_in);
	fclose(fp_out);
	return 0;
}
