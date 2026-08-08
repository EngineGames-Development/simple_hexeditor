#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 1024

void print_hex(unsigned char *buffer, int num) {
    for (int i = 0; i < num; i++) {
        if (i % 10 == 0) printf("\n");
        printf("%.2X ", buffer[i]);
    }
    printf("\n");
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        fprintf(stderr, "Error opening '%s': %s\n", argv[1], strerror(errno));
        return 1;
    }

    unsigned char buffer[BUFFER_SIZE];
    size_t num_of_bytes = fread(buffer, 1, BUFFER_SIZE, f);
    fclose(f);

    print_hex(buffer, (int)num_of_bytes);

    while (1) {
        char line[64];
        printf("> ");
        if (!fgets(line, sizeof(line), stdin)) break;

        char cmd = 0;
        int loc = -1, val = -1;
        int fields = sscanf(line, " %c%d %x", &cmd, &loc, &val);

        if (fields == 1 && cmd == 's') break;
        if (fields < 2) {
            fprintf(stderr, "Couldn't parse that. Use: p <loc> | e <loc> <hex> | s\n");
            continue;
        }

        if (loc < 0 || (size_t)loc >= num_of_bytes) {
            fprintf(stderr, "Location out of range (0..%zu)\n",
                    num_of_bytes ? num_of_bytes - 1 : 0);
            continue;
        }

        if (cmd == 'p') {
            int n = 10;
            if ((size_t)(loc + n) > num_of_bytes) n = (int)(num_of_bytes - loc);
            print_hex(buffer + loc, n);
        } else if (cmd == 'e') {
            if (val < 0 || val > 0xFF) {
                fprintf(stderr, "Value must be 00-FF\n");
                continue;
            }
            buffer[loc] = (unsigned char)val;
        } else if (cmd == 'q') {
            exit(0);
        } else {
            fprintf(stderr, "Unknown command '%c' (use p/e/s)\n", cmd);
        }
    }

    f = fopen(argv[1], "wb");
    if (!f) {
        fprintf(stderr, "Error opening '%s' for writing: %s\n", argv[1], strerror(errno));
        return 1;
    }
    fwrite(buffer, 1, num_of_bytes, f);
    fclose(f);

    return 0;
}
