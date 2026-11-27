//output header
#include<conio.h>
#include<stdio.h>
#include<ctype.h>
#include<windows.h>
#ifndef HEADER
	#include "header.h"
	#define HEADER
#endif
#define MONOCHROME 0x1
//#define DEB  //DEB stands for debug, if defined, switches to  default console so that printf and putchar works,thus it can be inserted anywhere in any code 
void initscreen(struct Screen screen,struct coord2D screendims,short start,short end);
void render_game(struct Player *plr,struct Screen screen,struct coord2D dims,short playerN);
void render_title(struct Player *plr,struct Screen screen,struct coord2D dims,short playerN);
void render_settings(struct Player *plr,struct Screen screen,struct coord2D dims,short playerN,short cursorpos);
void set_cursor_off();
void print(struct Player *plr,struct Screen screen,struct coord2D screendims);
#ifdef DEB 
void gxy(int y,int x);
void printline(char *str,int s);
#else
void getline(void *str,int s,char type,short x,short y);
#endif