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

int main()
{
    FILE *in = fopen("K.txt", "rb");
    FILE *out = fopen("K_zip.txt", "wb");

    if (in == NULL || out == NULL) {
        return 1;
    }

    compress(in, out);
    fclose(in);
    fclose(out);
    return 0;
}
