/* Name: Ashley Zhuge
* File: test for A05
* Date: Thu 19 Feb
*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "myfile.h"

int main() {
    const char* filename = "tolstoy.txt";
    myfile file;
    if (load(&file, filename) != 0) {
        printf("Could not open file\n");
        return 1;
    } else {
        printf("Loaded %s with %d lines\n", filename, file.num_lines);
    }

    if (save(&file, "test.txt") != 0) {
        printf("Could not save file\n");
        close(&file);
        return 1;
    }
    close(&file);
    return 0;
}
