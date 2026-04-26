#include <stdio.h>
#include <stdbool.h>

void compress(FILE *in, FILE *out) {
    if (in == NULL || out == NULL) return;
    unsigned char code_byte;
    unsigned char buffer[7];

    while (fscanf(in, "%c", &code_byte) != -1){
        size_t count_block = 0;
        bool flag_size = 1;
        for (size_t i = 0; i < 7 && flag_size; i++){
            if (fscanf(in, "%c", &buffer[i]) != -1){
                count_block++;
            }
            else flag_size = 0;
        }

        if (count_block == 7){
            unsigned char bit = 0;
            unsigned char mask = 1;
            unsigned char result_byte;
            for (size_t i = 0; i < 7; i++){
                bit = code_byte & mask;
                bit = bit << (7 - i);
                mask = mask << 1;
                result_byte = buffer[i] | bit;
                fprintf(out, "%c", result_byte);
            }
        }
        else {
            fprintf(out, "%c", code_byte);
            for (size_t i = 0; i < count_block; i++){
                fprintf(out, "%c", buffer[i]);
            }
        }
    }
}

void decompress(FILE *in, FILE *out){
    if (in == NULL || out == NULL) return;
    unsigned char buffer[7];

    while (fscanf(in, "%c", &buffer[0]) != -1){
        size_t count_block = 1;
        bool flag_size = 1;
        for (size_t i = 1; i < 7 && flag_size; i++){
            if (fscanf(in, "%c", &buffer[i]) != -1){
                count_block++;
            }
            else flag_size = 0;
        }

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

        }
        else {
            for (size_t i = 0; i < count_block; i++){
                fprintf(out, "%c", buffer[i]);
            }
        }
    }
}

int main()
{
    FILE *in = fopen("file.txt", "rb");
    FILE *out = fopen("file_zip.txt", "wb");

    if (in == NULL || out == NULL) {
        printf("File not found!");
        return 1;
    }

    compress(in, out);
    fclose(in);
    fclose(out);

    out = fopen("file_zip.txt", "rb");
    if (out == NULL) return 1;

    FILE *de_out = fopen("file_unzip.txt", "wb");
    decompress(out, de_out);
    fclose(de_out);
    return 0;
}
