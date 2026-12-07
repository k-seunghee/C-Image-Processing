#include "image_io.h"

int save_image(const char *f_name, const unsigned char *buf, int length) {
	FILE *fp;
	fp = fopen(f_name, "wb");
	if (fp == NULL)
		return 0;
	fwrite(buf, 1, length, fp);
	fclose(fp);

	return 1;
}
