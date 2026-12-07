#include "image_io.h"

int load_image(const char *f_name, unsigned char *buf, int length) {
	FILE *fp;
	fp = fopen(f_name, "rb");
	if (fp == NULL) {
		printf("그런 File 이 존재하지 않습니다.\n");
		return 0;
	}
	fread(buf, 1, length, fp);
	fclose(fp);

	return 1;
}

int save_image(const char *f_name, const unsigned char *buf, int length) {
	FILE *fp;
	fp = fopen(f_name, "wb");
	if (fp == NULL)
		return 0;
	fwrite(buf, 1, length, fp);
	fclose(fp);

	return 1;
}
