#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<graphics.h>
#define WIDE 1200
#define HIGH 700

int m;
int cardcount = 10;
int selectedCard = -1;
int currentState = 0;
int cardnumber[10] = { 0 };
IMAGE bk;
typedef struct {
	int ID;
	int x;
	int y;
	int w;
	int h;
	COLORREF color;
	char NAME[20];
}card;
card hand[10];//仅指摸牌数为10，目前技能逻辑不做考虑。
card number[18];

int chujudge(card hand[], int HandCount, int mx, int my);
void cardjudge(ExMessage msg, int cardcount);
void colorcardbk(int cardcount);
void initGame();
void shufflethecards(int cardcount);
void fill(int cardcount);

int main() {
	srand((unsigned int)time(NULL));
	initGame();
		cleardevice();
		
		fill(cardcount);//牌堆函数补上
		shufflethecards(cardcount);//洗牌函数
		//发牌
		BeginBatchDraw();
	while (true) {
		ExMessage msg = { 0 };
		while (peekmessage(&msg, EX_MOUSE)) {
			if (msg.message == WM_LBUTTONDOWN) {
				cardjudge(msg, cardcount);
			}
		}
		cleardevice();
		putimage(0, 0, &bk);
		colorcardbk(cardcount);
		FlushBatchDraw();
		Sleep(16);
	}
	closegraph();
	return 0;
}                                                                                                      //主函数结束
//以下为自定义函数
int chujudge(card hand[],int HandCount,int mx,int my)                                              //出牌时选牌，使用反向遍历,看点了第几张牌
{
	for (int i = HandCount -1;i >= 0;i--) {
		if (mx >= hand[i].x && my > hand[i].y 
			&& mx <= hand[i].x + hand[i].w
			&& my <= hand[i].y + hand[i].h)
		{
			return i;
		}
	}
	return -1;
}
void colorcardbk(int cardcount)
{
	for (int j = 0;j < cardcount;j++) {
		if (currentState == 0) {
			setfillcolor(hand[j].color);
			fillrectangle(hand[j].x, hand[j].y, hand[j].x + hand[j].w, hand[j].y + hand[j].h);
			setlinecolor(BLACK);
			rectangle(hand[j].x, hand[j].y, hand[j].x + hand[j].w, hand[j].y + hand[j].h);
			setbkmode(TRANSPARENT);
			settextcolor(BLACK);
			outtextxy(hand[j].x + 20, hand[j].y + 50, hand[j].NAME);
			}
	}
		if (currentState == 1) {
			for (int j = 0;j < cardcount;j++) {
				int drawY = hand[j].y;
				if (j == selectedCard) {
					drawY -= 20;
				}
				setfillcolor(hand[j].color);
				fillrectangle(hand[j].x, drawY, hand[j].x + hand[j].w, drawY + hand[j].h);
				setlinecolor(BLACK);
				rectangle(hand[j].x, drawY, hand[j].x + hand[j].w, drawY + hand[j].h);
				setbkmode(TRANSPARENT);
				settextcolor(BLACK);
				outtextxy(hand[j].x + 20, drawY + 50, hand[j].NAME);
			}
			setfillcolor(WHITE);
			fillrectangle(330, 480, 390, 510);
			setlinecolor(BLACK);
			rectangle(330, 480, 390, 510);
			setbkmode(TRANSPARENT);
			outtextxy(340,490,"取消");

			setfillcolor(WHITE);
			fillrectangle(800, 480, 860, 510);
			setlinecolor(BLACK);
			rectangle(800, 480, 860, 510);
			setbkmode(TRANSPARENT);
			outtextxy(810, 490, "出牌");
		}
}
void cardjudge(ExMessage msg, int cardcount) {
	int k = (hand, cardcount, msg.x, msg.y);
	if (currentState == 0&&k>=0) 
	{
		    selectedCard = k;
			currentState = 1;
			return;
	}
	if (currentState == 1) 
	{
		if (msg.x > 330 && msg.x < 390 && msg.y>480 && msg.y < 520) 
		{
			printf("取消出牌\n");
			currentState = 0;
			selectedCard = -1;
		}
		else if (msg.x > 800 && msg.x < 860 && msg.y>480 && msg.y < 520) 
		{
			printf("开始寻找目标\n");
			currentState = 0;
			selectedCard = -1;
		}
		else if (k >= 0) 
		{
			selectedCard = k;
		}
		else 
		{
			currentState = 0;
			selectedCard = -1;
		}
	}
	}
void initGame() {
	initgraph(WIDE, HIGH);
	loadimage(&bk, "D:\\bk sum\\pickbackground.png",WIDE,HIGH);
}
void shufflethecards(int cardcount)
{
	for (int j = 0;j < cardcount;j++)
	{
		number[j].ID = j;
	}
	for (int i = 0;i < 18;i++)
	{
		int m = rand() % (i + 1);
		int temp = number[m].ID;
		number[m].ID = number[i].ID;
		number[i].ID = temp;
	}
}

void fill(int cardcount) 
{
	for (int i = 0;i < cardcount;i++)
	{
		if (i % 3 == 0) {
			strcpy(number[i].NAME, "杀");
		}
		else if (i % 3 == 1) {
			strcpy(number[i].NAME, "闪");
		}

		else {
			strcpy(number[i].NAME, "桃");
		}
	}
}