/* 랜덤 원 그리기: 검은 배경에 위치·반지름·밝기가 무작위인 원 30개를 그려 raw 영상으로 저장
 * 빌드: random_circles.c 와 save_image.c 를 함께 컴파일
 * 출력 : 실행 중 입력한 파일 이름
 */
#include "image_io.h"
#include <time.h>
#define SIZE 256

int main(void) {
	char fname[100];
	unsigned char img[SIZE][SIZE];
	int i, j, k;
	int x, y, r, level;   /* 원의 중심(x, y), 반지름 r, 밝기 level */
	int status;

	srand((unsigned)time(NULL));
	memset(img, 0, SIZE * SIZE);

	for (k = 0; k < 30; k++) {
		x = rand() % SIZE;
		y = rand() % SIZE;
		r = rand() % 127;
		level = rand() % 101;
		for (i = 0; i < SIZE; i++)
			for (j = 0; j < SIZE; j++)
				if ((j - x) * (j - x) + (i - y) * (i - y) < r * r)
					img[i][j] = level;
	}

	memset(fname, 0, 100);
	printf("저장할 FILE 이름을 입력하시오: ");
	scanf("%99s", fname);
	status = save_image(fname, &img[0][0], SIZE * SIZE);
	if (status != 0)
		printf("성공적으로 작업마침\n");
	else
		printf("실패\n");
	return 0;
}
