/* 원형 마스크 + 밝기 반전: 원 안쪽만 남기고 밝기를 반전(255 - 값)
 * 빌드: circle_mask_inverted.c 와 image_io.c 를 함께 컴파일
 * 입력 : c:/sample/lena.raw (256x256, 8bit 흑백)
 * 출력 : 실행 중 입력한 파일 이름
 */
#include "image_io.h"
#define SIZE 256
#define CENTER 127
#define RADIUS 80

int main(void) {
	char fname[100];
	unsigned char buf[SIZE][SIZE];   /* 결과 */
	unsigned char src[SIZE][SIZE];   /* 원본 (밝기 반전 후 사용) */
	int i, j, status;

	if (load_image("c:/sample/lena.raw", &src[0][0], SIZE * SIZE) == 0)
		return 1;

	for (i = 0; i < SIZE; i++)
		for (j = 0; j < SIZE; j++)
			src[i][j] = 255 - src[i][j];

	memset(buf, 0, SIZE * SIZE);
	for (i = 0; i < SIZE; i++)
		for (j = 0; j < SIZE; j++)
			if ((j - CENTER) * (j - CENTER) + (i - CENTER) * (i - CENTER) < RADIUS * RADIUS)
				buf[i][j] = src[i][j];

	memset(fname, 0, 100);
	printf("저장할 FILE 이름을 입력하시오: ");
	scanf("%99s", fname);
	status = save_image(fname, &buf[0][0], SIZE * SIZE);
	if (status == 0)
		printf("쓰기 오류\n");
	else
		printf("작업 성공\n");
	return 0;
}
