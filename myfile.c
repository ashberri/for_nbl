/*
* Name: Ashley Zhuge
* Date: Thu 19 Feb
* File: myfile.c to be used w myfile.h
*/
#include "myfile.h"

/* return 1 on error (including file not found), 0 on success */
int load(myfile* file, const char* filename) {
    FILE* fp;
    char line[256];

    if (file == NULL || filename == NULL) {
        return 1;
    }

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return 1;
    }

    file->head = NULL;
    file->tail = NULL;
    file->num_lines = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        lineNode* curLine = malloc(sizeof(lineNode));
        if (curLine == NULL) {
            fclose(fp);
            close(file);
            return 1;
        }

        strncpy(curLine->lineText, line, sizeof(curLine->lineText) - 1);
        curLine->lineText[sizeof(curLine->lineText) - 1] = '\0';
        curLine->next = NULL;
        curLine->prev = file->tail;

        if (file->tail != NULL) {
            file->tail->next = curLine;
        } else {
            file->head = curLine;
        }
        file->tail = curLine;
        file->num_lines++;
    }

    fclose(fp);
    return 0;
}

int save(myfile* file, const char* filename) {
    FILE* check;
    FILE* fp;
    lineNode* cur;

    if (file == NULL || filename == NULL) {
        return 1;
    }

    /* do not overwrite existing file */
    check = fopen(filename, "r");
    if (check != NULL) {
        fclose(check);
        printf("File already exists, did not overwrite\n");
        return 1;
    }

    fp = fopen(filename, "w");
    if (fp == NULL) {
        return 1;
    }

    cur = file->head;
    while (cur != NULL) {
        if (fputs(cur->lineText, fp) == EOF) {
            fclose(fp);
            return 1;
        }
        cur = cur->next;
    }

    fclose(fp);
    return 0;
}

void close(myfile* file) {
    lineNode* cur;

    if (file == NULL) {
        return;
    }

    cur = file->head;
    while (cur != NULL) {
        lineNode* garbage = cur;
        cur = cur->next;
        free(garbage);
    }

    file->head = NULL;
    file->tail = NULL;
    file->num_lines = 0;
}

