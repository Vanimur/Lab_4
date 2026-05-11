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

    int status = 1;

    if (fprintf(out, "0\n") < 0) status = 2;

    unsigned char code_byte;
    unsigned char buffer[8];
    unsigned char el;

    unsigned char bit;
    unsigned char mask;
    unsigned char result_byte;

    size_t count_block = 0;
    bool file_empty_flag = 1;
    while ((fscanf(in, "%c", &el) != -1) && (status == 1)){
        file_empty_flag = 0;
        if (el > 127) status = 5;
        buffer[count_block++] = el;

        if (count_block == 8){
            code_byte = buffer[0];
            bit = 0;
            mask = 1;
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

    if (file_empty_flag) status = 4;

    if ((status == 1) && (count_block > 0)) {
        for (size_t i = 0; (i < count_block) && (status == 1); i++){
            if (fprintf(out, "%c", buffer[i]) < 0) {
                status = 2;
            };
        }
    }

    if (status == 1) {
        if (fseek(out, 0, SEEK_SET) != 0) status = 2;
        fprintf(out, "%c", '0' + count_block);
    }

    fclose(in);
    if (fclose(out) != 0) status = 3;
    if (status != 1) {
        if (remove(output_file) != 0) status = 3;
    }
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

    unsigned char tail_char, newline;

    if (fscanf(in, "%c%c", &tail_char, &newline) < 2) {
        fclose(in);
        fclose(out);
        remove(output_file);
        return 4;
    }

    size_t tail_len = tail_char - '0';

    unsigned char buffer[7];
    unsigned char el;
    size_t count_block = 0;

    int status = 1;
    bool file_empty_flag = 1;

    int res = fscanf(in, "%c", &el);
    unsigned char next_byte;
    int next_res;
    unsigned char bit;
    unsigned char mask;
    unsigned char result_byte;
    while ((res != -1) && (status == 1)){
        file_empty_flag = 0;
        buffer[count_block++] = el;

        if (count_block == 7){

            next_res = fscanf(in, "%c", &next_byte);

            if (next_res != -1 || tail_len == 0) {
                bit = 0;
                mask = 1;
                result_byte = 0;
                for (size_t i = 0; i < 7; i++){
                    bit = buffer[i] >> 7;
                    bit = bit & mask;
                    bit = bit << i;
                    result_byte = result_byte | bit;
                }

                fprintf(out, "%c", result_byte);
                mask = 1;
                mask = ~(mask << 7);
                for (size_t i = 0; i < 7; i++){
                    buffer[i] = buffer[i] & mask;
                    if (fprintf(out, "%c", buffer[i]) < 0) status = 2;
                }

                if (next_res != -1) {
                    el = next_byte;
                    res = next_res;
                    count_block = 0;
                } else {
                    res = -1;
                    count_block = 0;
                }
            }
            else {
                res = -1;
            }
        }
        else {
            res = fscanf(in, "%c", &el);
        }
    }

    if (file_empty_flag) status = 4;

    if ((status == 1) && (count_block > 0)) {
        for (size_t i = 0; i < count_block; i++){
            if (fprintf(out, "%c", buffer[i]) < 0) status = 2;
        }
    }

    fclose(in);
    if (fclose(out) != 0) status = 3;
    if (status != 1) {
        if (remove(output_file) != 0) status = 3;
    }
    return status;
}

int main()
{
    // FILE *in = fopen("file_ascii.txt", "wb");
    // for (size_t i = 0; i < 128; i++){
    //     fprintf(in, "%c", i);
    // }
    // fclose(in);

    //char input_file[100] = "..\\..\\..\\story.txt";
    //char input_file[100] = "..\\..\\..\\file_15.txt";
    //char input_file[100] = "..\\..\\..\\file_16.txt";
    char input_file[100] = "..\\..\\..\\file_ascii.txt";
    //char input_file[100] = "..\\..\\..\\big_file_ascii.txt";
    //char input_file[100] = "..\\..\\..\\russian_symbols.txt";
    //char input_file[100] = "..\\..\\..\\empty.txt";
    //char input_file[100] = "..\\..\\..\\file_NULLS.txt";
    //char input_file[100] = "..\\..\\..\\file_ABC.txt";
    //char input_file[100] = "..\\..\\..\\file_ascii_with_NULL.txt";

    //int comp = compress("E:\\story.txt", "E:\\story_comp.txt");
    int comp = compress(input_file, "..\\..\\..\\compressed_file.txt");
    if (comp != 1){
        printf("Comp error: %d", comp);
        return 0;
    };

    //int decomp = decompress("E:\\story_comp.txt", "E:\\de_story.txt");
    int decomp = decompress("..\\..\\..\\compressed_file.txt", "..\\..\\..\\decompressed_file.txt");
    if (decomp != 1){
        printf("Decomp error: %d", decomp);
        return 0;
    };

    return 0;
}
