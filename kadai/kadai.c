// 星を紡ぐ精霊
// ドット絵・テーマ曲・コードの作成に生成AIを使用。
// 外部素材は使用していない。
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../mml/mml_lib.h"

#define FRAMES 2
#define LOOPS 40
#define SPEED 400000

#define _ 17
#define H 255
#define F 223
#define K 60
#define P 141
#define W 183
#define Y 222
#define S 179

unsigned char dot[FRAMES][16][16] = {
    {
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
        {_,_,Y,_,_,_,_,_,_,_,_,_,_,_,_,_},
        {_,_,_,_,_,_,_,_,_,_,_,_,_,Y,_,_},
        {_,_,_,_,_,_,H,H,H,H,_,_,_,_,_,_},
        {_,_,_,_,_,H,H,H,H,H,H,_,_,_,_,_},
        {_,_,_,_,H,H,H,H,H,H,H,H,_,_,_,_},
        {_,_,_,_,H,F,K,F,F,K,F,H,_,_,_,_},
        {_,_,_,_,H,F,F,F,F,F,F,H,_,_,Y,_},
        {_,_,_,_,_,H,F,F,F,F,H,_,_,Y,Y,Y},
        {_,_,_,_,_,_,H,H,H,H,_,_,_,_,Y,_},
        {_,_,_,_,W,P,P,P,P,P,P,W,_,_,S,_},
        {_,_,_,W,W,P,P,Y,P,P,P,W,W,_,S,_},
        {_,_,_,_,_,P,P,P,P,P,P,_,_,_,S,_},
        {_,_,_,_,P,P,P,P,P,P,P,P,_,_,S,_},
        {_,_,_,_,_,H,_,_,_,_,H,_,_,_,_,_},
        {_,_,_,_,_,_,_,_,_,_,Y,_,_,_,_,_},
    },
    {
        {_,_,_,_,_,_,_,_,_,_,Y,_,_,_,_,_},
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
        {_,_,_,_,_,_,H,H,H,H,_,_,_,_,_,_},
        {_,_,_,_,_,H,H,H,H,H,H,_,_,_,_,_},
        {_,_,_,_,H,H,H,H,H,H,H,H,_,_,_,_},
        {_,_,_,_,H,F,K,F,F,K,F,H,_,_,_,_},
        {_,_,_,_,H,F,F,F,F,F,F,H,_,_,Y,_},
        {_,_,_,_,_,H,F,F,F,F,H,_,_,Y,Y,Y},
        {_,_,_,_,_,_,H,H,H,H,_,_,_,_,Y,_},
        {_,_,_,W,W,P,P,P,P,P,P,W,W,_,S,_},
        {_,_,_,_,W,P,P,Y,P,P,P,W,_,_,S,_},
        {_,_,_,_,_,P,P,P,P,P,P,_,_,_,S,_},
        {_,_,_,_,P,P,P,P,P,P,P,P,_,_,S,_},
        {_,_,_,_,_,H,_,_,_,_,H,_,_,_,_,_},
        {_,_,Y,_,_,_,_,_,_,_,_,_,_,_,_,_},
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    },
};

int main(void)
{
    // オリジナルテーマ曲（約16秒）
    char theme[] =
        "T120 @1 Q7 V8 O5 L8"
        "A E A B >C4 <B A"
        "G E G A B4 G E"
        "F A >C E D4 C <A"
        "E G B >D C4 <B G"
        "A E A B >E4 D C"
        "<G B >D C <B4 G E"
        "F A >C D E4 D C"
        "<B G E G A2";

    mml_to_wav(theme, "theme.wav");
    system("afplay theme.wav &");

    static char buf[1 << 15];
    setvbuf(stdout, buf, _IOFBF, sizeof(buf));

    for (int k = 0; k < LOOPS; k++) {
        printf("\033[H\033[J\033[?7l");
        for (int y = 0; y < 16; y++) {
            for (int x = 0; x < 16; x++) {
                int a = dot[k % FRAMES][y][x];
                printf("\033[48;5;%dm  \033[0m", a);
            }
            printf("\n");
        }
        fflush(stdout);
        usleep(SPEED);
    }
    printf("\033[0m\033[?7h");
    fflush(stdout);
    return 0;
}
