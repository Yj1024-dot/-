#include <stdio.h>
#include <string.h>

#define ROWS 6
#define COLS 7
#define MAX_HP 100
#define MAX_STEPS 60
#define NAME_LEN 49

int main(void)
{
    const char MAZE[ROWS][COLS + 1] = {
        "#######",
        "#S..#.#",
        "###..#",
        "#.....#",
        "#.###E#",
        "#######"
    };
    const char WALL = '#', ROAD = 'S', START = 'S';
    const char EXIT = 'E', MARK = '*', HERO = '@';

    const char DIR_KEY[4] = {'w', 's', 'a', 'd'};
    const int DIR_DR[4] = {-1, 1, 0, 0};
    const int DIR_DC[4] = {0, 0, -1, 1};

    printf("=================================\n");
    printf("             迷宫勇者             \n");
    printf("         lecture2~lecture4       \n");
    printf("=================================\n");
    printf("  玩法:w/上 s/下 a/左 d/右 q/退出  \n");
    printf("目标：找到出口 E\n");
    printf("地图: # 墙  道路  S 起点  E 出口  * 走过  @ 玩家\n");

    char name[NAME_LEN + 1];
    int hp = MAX_HP;
    int gold = 0, steps = 0;

    printf("请输入你的姓名：");
    scanf("%49s", name);
    if (strlen(name) == 0)
        strcpy(name, "勇者");
    printf("请输入初始金币数：");
    scanf("%d", &gold);

    printf("\n============================\n");
    printf("玩家姓名: %s(姓名长度 %d 字符)\n", name, (int)strlen(name));
    printf("%-8s%6d\n", "生命值", hp);
    printf("%-8s%6d\n", "金币", gold);
    printf("状态：存活 = %d, 富有 = %d\n", hp > 0, gold >= 100);
    printf("==============================\n");

    char board[ROWS][COLS + 1];
    int rows = ROWS, cols = COLS, i, j, k;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++)
            board[i][j] = MAZE[i][j];
        board[i][cols] = '\0';
    }

    printf("\n地图大小:%d 行 %d 列，共 %d 个格子\n", rows, cols, rows * cols);

    int sr = 0, sc = 0, er = 0, ec = 0, r, c;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (board[i][j] == START) { sr = i; sc = j; }
            if (board[i][j] == EXIT) { er = i; ec = j; }
        }
    }
    r = sr; c = sc;
    printf("起点坐标 (%d,%d),出口坐标 (%d,%d)\n", sr, sc, er, ec);

    int stat[128] = {0};
    int walkable[ROWS][COLS] = {0};
    int walkableCount = 0;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            stat[(int)board[i][j]]++;
            if (board[i][j] != WALL) { walkable[i][j] = 1; walkableCount++; }
        }
    }
    printf("地图统计：墙 %d, 道路 %d, 起点 %d, 出口 %d\n",
           stat[(int)WALL], stat[(int)ROAD], stat[(int)START], stat[(int)EXIT]);
    printf("可走格子 %d 个(起点和出口)\n", walkableCount);

    const int TR_R[5] = {1, 1, 2, 3, 4};
    const int TR_C[5] = {3, 5, 5, 1, 1};
    const char TR_NAME[5][10] = {"宝藏", "陷阱", "音乐", "钻石", "宝箱"};
    const int TR_VAL[5] = {30, 1, 120, 25, 1};
    int trTaken[5] = {0};

    const int TP_R[3] = {2, 3, 3};
    const int TP_C[3] = {3, 2, 4};
    const int TP_DMG[3] = {12, 8, 18};

    char bagName[10][10];
    int bagNum[10] = {0};
    int bagKinds = 0, hasKey = 0;
    int visited[ROWS][COLS] = {0};
    int pathR[MAX_STEPS], pathC[MAX_STEPS];
    int pathLen = 0;

    board[r][c] = MARK;
    visited[r][c] = 1;
    pathR[pathLen] = r; pathC[pathLen] = c; pathLen++;

    int alive = 1, won = 0;
    while (alive && steps < MAX_STEPS) {
        char view[ROWS][COLS + 1];
        for (i = 0; i < rows; i++) {
            for (j = 0; j < cols; j++)
                view[i][j] = board[i][j];
            view[i][cols] = '\0';
        }
        view[r][c] = HERO;

        for (i = 0; i < 40; i++) {
            putchar('-');
        }
        putchar('\n');
        printf("    ");
        for (j = 0; j < cols; j++) printf("%d", j);
        printf("\n");
        for (i = 0; i < rows; i++) {
            printf("%d   ", i);
            for (j = 0; j < cols; j++) printf("%c ", view[i][j]);
            printf("\n");
        }
        for (i = 0; i < 40; i++) {
            putchar('-');
        }
        putchar('\n');
        printf("生命值%5d  金币%6d  步数%5d\n", hp, gold, steps);
        printf("    出口位置 (%d,%d)\n", er, ec);
        if (hp < 30) printf(">> 生命值过低！(3,1) 还有金币\n");

        char cmd;
        int dr = 0, dc = 0, hit = 0, nr, nc;
        printf("移动(w 上/s 下/a 左/d 右/q 退出): ");
        scanf("%c",&cmd);
        if(cmd == 'q'){printf("你选择了退出游戏。\n");break;}

        for (k = 0; k < 4; k++) {
            if (cmd == DIR_KEY[k]) {
                dr = DIR_DR[k]; dc = DIR_DC[k]; hit = 1; break;
            }
        }
        if (!hit) { printf("输入无效的指令,只能输入w/a/s/d/q。\n"); continue; }

        nr = r + dr; nc = c + dc;
        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || board[nr][nc] == WALL) {
            printf("这条路走不通！\n");
            continue;
        }

        if (board[r][c] != EXIT) board[r][c] = MARK;
        r = nr; c = nc;
        steps++;
        hp -= 1;
        pathR[pathLen] = r; pathC[pathLen] = c; pathLen++;

        if (visited[r][c]) printf("（这块地你已经走过了）\n");
        visited[r][c] = 1;

        for(k = 0;k < 3;k++){
            if(TP_R[k] == r&&TP_C[k] == c){
                hp -= TP_DMG[k];
                printf("你踩到了陷阱，减少 %d 点血量，剩余 %d\n",TP_DMG[k],hp > 0?hp:0);
                break;
            }
        }

        for (k = 0; k < 5; k++) {
            if (!trTaken[k] && TR_R[k] == r && TR_C[k] == c) {
                trTaken[k] = 1;
                printf("你捡到了《%s》，获得了 %d！\n", TR_NAME[k], TR_VAL[k]);
                int hit2 = -1, m;
                for (m = 0; m < bagKinds; m++) {
                    if (strcmp(bagName[m], TR_NAME[k]) == 0) { hit2 = m; break; }
                }
                if (hit2 == -1) {
                    strcpy(bagName[bagKinds], TR_NAME[k]);
                    bagNum[bagKinds] = TR_VAL[k];
                    bagKinds++;
                } else {
                    bagNum[hit2] += TR_VAL[k];
                }

                if (strcmp(TR_NAME[k], "宝藏") == 0 || strcmp(TR_NAME[k], "音乐") == 0)
                    gold += TR_VAL[k];
                else if (strcmp(TR_NAME[k], "钻石") == 0)
                    hp = (hp + TR_VAL[k] > MAX_HP) ? MAX_HP : hp + TR_VAL[k];
                else if (strcmp(TR_NAME[k], "宝箱") == 0)
                    hasKey = 1;
                break;
            }
        }

        if (hp > 0 && board[r][c] == EXIT) {
            printf("你看到了出口的光芒！\n");
            if (hasKey) { printf("你找到了钥匙，打开了出口的门。\n"); won = 1; alive = 0; }
            else printf("你需要找到钥匙才能打开出口的门。\n");
        }
        if (hp <= 0) {
            hp = 0;
            alive = 0;
            printf("生命值耗尽，勇士失败了。\n");
        }
    }

    printf("\n================================\n");
    printf("                    游戏总结\n");
    printf("%-8s%s\n", "勇士", name);
    printf("%-8s%s\n", "结果", won ? "通关了" : "未通关");
    printf("%-8s%6d\n", "生命值", hp);
    printf("%-8s%6d\n", "金币", gold);
    printf("%-8s%6d\n", "步数", steps);
    printf("%-8s%d 金币/步\n", "收益比", gold / (steps > 0 ? steps : 1));
    printf("背包情况：");
    for (k = 0; k < bagKinds; k++) printf("  %s x%d", bagName[k], bagNum[k]);
    printf("\n");

    char rank;
    if (won && hp >= 60) rank = 'S';
    else if (won) rank = 'A';
    else if (hasKey) rank = 'B';
    else if (steps < MAX_STEPS && hp > 0) rank = 'C';
    else rank = 'D';
    printf("等级：%c\n", rank);

    printf("\n最近 5 步：");
    for (i = (pathLen > 5 ? pathLen - 5 : 0); i < pathLen; i++)
        printf("(%d,%d)", pathR[i], pathC[i]);
    printf("\n逆序回放: ");
    for (i = pathLen - 1; i >= 0; i--) printf("(%d,%d)", pathR[i], pathC[i]);

    printf("\n完整回放: \n");
    for (i = 0; i < pathLen; i++)
        printf("  第 %2d 步  (%d, %d)  %c\n", i + 1, pathR[i], pathC[i], MAZE[pathR[i]][pathC[i]]);

    int seen = 0, unseen = 0;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (walkable[i][j] && visited[i][j]) seen++;
            else if (walkable[i][j]) unseen++;
        }
    }
    printf("\n已探索区域: %.1f%%(探索 %d/%d格)\n",
           walkableCount ? seen * 100.0 / walkableCount : 0.0, seen, walkableCount);
    printf("未探索的格子 %d 个\n", unseen);
    printf("\n还能够再走一步吗:%d\n", hp > 0 && hasKey);
    return 0;
}