#ifndef SHELL_H
#define SHELL_H

#define INPUT_BUF_SIZE 64
#define CMD_BUF_SIZE 5

typedef struct {
    char input_buf[INPUT_BUF_SIZE];
    int input_len;

    char cmd_buf[CMD_BUF_SIZE][INPUT_BUF_SIZE];
    int cmd_cnt;
    int cmd_index;
} shell;

#endif
