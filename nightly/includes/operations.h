#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#ifndef HEADER
	#include "header.h"
	#define HEADER
#endif
//game related
char isblockfitting(struct Player plr,short posoffx,short posoffy);
void proccessblock(struct Player *plr);
unsigned short flip_left(unsigned short block,short dim);
void placeBlock(struct Player plr);
void placeGarbage(struct Player target);
char tryclearblock(struct Player plr);
void tryflip(struct Player *plr);
unsigned int my_rand(unsigned int *seed);

//bit manipulation
unsigned char isbit(unsigned long  long a,char pos);
long  long select_bits(long  long byte,int start,int  N);
void movebits(unsigned long  long *a,char posStart,char posEnd,char amount);
unsigned char countbits(unsigned long long byte);

//array manipulation
void initarr(void*pin,char type,short size,unsigned long  long initval);
void moveA(char *pin,int Str,int End,int Am);
void insertsort(struct HighScore *pin,int size,int st);
short Lsearch(short *pin,short size,short item);