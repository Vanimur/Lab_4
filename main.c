#include <stdio.h>
#include <stdbool.h>

void compress(FILE *in, FILE *out) {
    if (in == NULL || out == NULL) return;
    unsigned char code_byte;
    unsigned char buffer[8];
    unsigned char el;

    size_t count_block = 0;
    while (fscanf(in, "%c", &el) != -1){
        buffer[count_block++] = el;

        if (count_block == 8){
            code_byte = buffer[0];
            unsigned char bit = 0;
            unsigned char mask = 1;
            unsigned char result_byte;
            for (size_t i = 1; i < 8; i++){
                bit = code_byte & mask;
                bit = bit << (7 - (i-1));
                result_byte = buffer[i] | bit;
                fprintf(out, "%c", result_byte);
                mask = mask << 1;
            }
            count_block = 0;
        }
    }

    if (count_block > 0) {
        for (size_t i = 0; i < count_block; i++){
            fprintf(out, "%c", buffer[i]);
        }
    }
}

void decompress(FILE *in, FILE *out){
    if (in == NULL || out == NULL) return;
    unsigned char buffer[7];
    unsigned char el;
    size_t count_block = 0;

    while (fscanf(in, "%c", &el) != -1){
        buffer[count_block++] = el;

        if (count_block == 7){
            unsigned char bit;

            unsigned char mask = 1;

            unsigned char result_byte = 0;
            for (size_t i = 0; i < 7; i++){
                bit = buffer[i] >> 7;
                bit = bit & mask;
                bit = bit << i;
                result_byte = result_byte | bit;
            }

            if (result_byte == 0) {
                for (size_t i = 0; i < 7; i++){
                    fprintf(out, "%c", buffer[i]);
                }
            }
            else {
                fprintf(out, "%c", result_byte);
                mask = 1;
                mask = ~(mask << 7);
                for (size_t i = 0; i < 7; i++){
                    buffer[i] = buffer[i] & mask;
                    fprintf(out, "%c", buffer[i]);
                }
            }
            count_block = 0;
        }
    }

    if (count_block > 0) {
        for (size_t i = 0; i < count_block; i++){
            fprintf(out, "%c", buffer[i]);
        }
    }
}

int main()
{
    FILE *in = fopen("file.txt", "r");
    FILE *out = fopen("file_zip.txt", "w");

    if (in == NULL || out == NULL) {
        printf("File not found!");
        if (in) fclose(in);
        if (out) fclose(out);
        return 1;
    }

    compress(in, out);
    fclose(in);
    fclose(out);

    out = fopen("file_zip.txt", "r");
    if (out == NULL) return 1;

    FILE *de_out = fopen("file_unzip.txt", "w");
    if (de_out == NULL){
        if (out) fclose(out);
        return 1;
    }

    decompress(out, de_out);
    fclose(de_out);
    fclose(out);

    return 0;
}
