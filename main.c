#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s <file> [start_offset] [length]\n", prog_name);
}

int parse_offset(const char *str, long *out) {
    char *endptr;
    *out = strtol(str, &endptr, 0);
    if (endptr == str || *endptr != '\0') {
        return -1;
    }
    return 0;
}

void dump_data(const unsigned char *data, long length, long base_offset) {
    for (long i = 0; i < length; i += 16) {
        printf("%08lX  ", base_offset + i);
        for (long j = 0; j < 16; j++) {
            if (i + j < length) {
                printf("%02X ", data[i + j]);
            } else {
                printf("   ");
            }
        }
        printf(" |");
        for (long j = 0; j < 16; j++) {
            if (i + j < length) {
                unsigned char c = data[i + j];
                putchar(isprint(c) ? c : '.');
            } else {
                putchar(' ');
            }
        }
        printf("|\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    long offset = 0;
    long length = 256;

    if (argc >= 3) {
        if (parse_offset(argv[2], &offset) != 0) {
            fprintf(stderr, "Invalid offset: %s\n", argv[2]);
            return 1;
        }
    }
    if (argc >= 4) {
        if (parse_offset(argv[3], &length) != 0 || length < 0) {
            fprintf(stderr, "Invalid length: %s\n", argv[3]);
            return 1;
        }
    }

    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    long filesize = ftell(fp);
    rewind(fp);

    if (offset > filesize) {
        fprintf(stderr, "Offset %ld beyond file size %ld.\n", offset, filesize);
        fclose(fp);
        return 1;
    }

    if (offset + length > filesize) {
        length = filesize - offset;
    }

    if (length == 0) {
        printf("Nothing to display (empty range).\n");
        fclose(fp);
        return 0;
    }

    fseek(fp, offset, SEEK_SET);
    unsigned char *buffer = (unsigned char*)malloc(length);
    if (!buffer) {
        fprintf(stderr, "Memory allocation error.\n");
        fclose(fp);
        return 1;
    }

    size_t bytes_read = fread(buffer, 1, length, fp);
    if (bytes_read < (size_t)length) {
        length = bytes_read;
    }

    dump_data(buffer, length, offset);

    free(buffer);
    fclose(fp);
    return 0;
}
