#include <stdio.h>
#include <stdbool.h>

bool compress(char *input_file, char *output_file) {
    if (input_file == NULL || output_file == NULL) return 0;

    FILE *in = fopen(input_file, "rb");

    if (in == NULL){
        return 0;
    }

    FILE *out = fopen(output_file, "wb");

    if (out == NULL){
        if (in) fclose(in);
        return 0;
    }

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

    fclose(in);
    fclose(out);
    return 1;
}

bool decompress(char *input_file, char *output_file){
    if (input_file == NULL || output_file == NULL) return 0;

    FILE *in = fopen(input_file, "rb");
    if (in == NULL){
        return 0;
    }

    FILE *out = fopen(output_file, "wb");

    if (out == NULL){
        if (in) fclose(in);
        return 0;
    }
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
    fclose(in);
    fclose(out);
    return 1;
}

int main()
{

    if (compress("file.txt", "file_comp.txt") != 1){
        return 1;
    };

    if (decompress("file_comp.txt", "out_file.txt") != 1){
        return 1;
    };

    return 0;
}
