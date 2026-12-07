/* 실습과제 1-2: 두 영상을 합치되 사용자로부터 밝기 비율을 입력받기
 * 입력 : c:/sample/lena.raw, c:/sample/flower.raw (256x256, 8bit 흑백)
 * 출력 : c:/sample/practice.raw
 * lena 비율을 x(0~1)로 받으면 flower 비율은 (1 - x)로 하여 가중 평균을 계산한다.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int main(void) {
	unsigned char lena[256][256];
	unsigned char flower[256][256];
	unsigned char sum[256][256];
	FILE *fp1, *fp2, *fp3;
	int i, j, temp;
	float x;

	fp1 = fopen("c:/sample/lena.raw", "rb");
	fp2 = fopen("c:/sample/flower.raw", "rb");
	if (fp1 == NULL || fp2 == NULL) {
		printf("입력 파일을 열 수 없습니다.\n");
		return 1;
	}
	fread(lena, 1, 256 * 256, fp1);
	fread(flower, 1, 256 * 256, fp2);

	printf("lena의 밝기 비율(0~1)을 입력하시오: ");
	scanf("%f", &x);
	if (x < 0 || x > 1) {
		printf("0~1 사이 값을 입력해야 합니다.\n");
		return 1;
	}
	printf("flower의 밝기 비율(0~1)은 %f입니다.\n", 1 - x);

	/* unsigned char에 직접 더하면 255를 넘을 때 값이 되감기므로(오버플로)
	 * int로 계산한 뒤 0~255로 제한해서 저장한다. */
	for (i = 0; i < 256; i++)
		for (j = 0; j < 256; j++) {
			temp = (int)(x * lena[i][j] + (1 - x) * flower[i][j]);
			if (temp > 255)
				temp = 255;
			sum[i][j] = (unsigned char)temp;
		}

	fp3 = fopen("c:/sample/practice.raw", "wb");
	fwrite(sum, 1, 256 * 256, fp3);

	fclose(fp1);
	fclose(fp2);
	fclose(fp3);
	return 0;
}
