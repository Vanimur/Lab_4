#include <stdio.h>
#include <stdbool.h>

int compress(char *input_file, char *output_file) {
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
    int status = 1;
    bool file_empty_flag = 1;
    while ((fscanf(in, "%c", &el) != -1) && (status == 1)){
        file_empty_flag = 0;
        if (el > 127 || el == 0){
            status = 4;
        }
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
                if (fprintf(out, "%c", result_byte) < 0) {
                    status = 2;
                };
                mask = mask << 1;
            }
            count_block = 0;
        }
    }

    if (file_empty_flag){
        status = 5;
    }

    if ((status == 1) && (count_block > 0)) {
        for (size_t i = 0; (i < count_block) && (status == 1); i++){
            if (fprintf(out, "%c", buffer[i]) < 0) {
                status = 2;
            };
        }
    }

    fclose(in);
    if (fclose(out) != 0) status = 3;
    if (status != 1) remove(output_file);
    return status;
}

int decompress(char *input_file, char *output_file){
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

    int status = 1;
    bool file_empty_flag = 1;
    while ((fscanf(in, "%c", &el) != -1) && (status == 1)){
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
                    if (fprintf(out, "%c", buffer[i]) < 0) status = 2;
                }
            }
            else {
                fprintf(out, "%c", result_byte);
                mask = 1;
                mask = ~(mask << 7);
                for (size_t i = 0; i < 7; i++){
                    buffer[i] = buffer[i] & mask;
                    if (fprintf(out, "%c", buffer[i]) < 0) status = 2;
                }
            }
            count_block = 0;
        }
    }

    if (file_empty_flag){
        status = 5;
    }

    if ((status == 1) && (count_block > 0)) {
        for (size_t i = 0; i < count_block; i++){
            if (fprintf(out, "%c", buffer[i]) < 0) status = 2;
        }
    }

    fclose(in);
    if (fclose(out) != 0) status = 3;
    if (status != 1) remove(output_file);
    return 1;
}

int main()
{
    // FILE *in = fopen("file.txt", "wb");
    // for (size_t i = 0; i < 8; i++){
    //     fprintf(in, "%c", '\0');
    // }
    // fclose(in);

    int comp = compress("file.txt", "file_comp.txt");
    if (comp != 1){
        printf("%d", comp);
        return 1;
    };

    int decomp = decompress("file_comp.txt", "out_file.txt");
    if (decomp != 1){
        printf("%d", decomp);
        return 1;
    };

    return 0;
}
