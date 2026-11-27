//workingnight multy

#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<unistd.h>
#include<windows.h>

#include "includes/header.h"
#define HEADER
#include "includes/output.h"
#include "includes/operations.h"

//WINFUNC: GETINPUT, ISPAUSE
#define INPUTPRESSED(type,input,previnput) (((input)&(type))&& !((previnput)&(type)))

short get_inp(char *ctrlmask,char *prvmask,short *ctrl,short ctrlN,short arepressedmask);
void initplr(struct Player *plr,short pl_i);
void settings(struct Player *plr);
void makenewgame(struct Player *plr,struct Screen scr,struct coord2D dims);
void init(struct Player *plr,struct Screen *scr,struct coord2D dims);
void deinit(struct Player *plr,struct Screen *scr,struct coord2D dims);
void loss(short state);
char gamestep(struct Player *plr);
char pause();
int clearblc(struct Player *plr,short pl_i);
unsigned short playerN=1;
const unsigned short  blocks[BLOCKCOUNT]={J,L,Z,O,T,I,S},blocks_colors[BLOCKCOUNT]={DARKBLUE, FOUX , RED, CYAN, YELLOW , ORANGE , GREEN};
struct Screen screen;
struct coord2D screendims={120,30};
#ifdef WIN
	short ctrl_preset[2][2][CTRLSIZE]={
	{{VK_UP,VK_LEFT,VK_DOWN,VK_RIGHT,VK_OEM_COMMA,VK_OEM_PERIOD,VK_SPACE},{'W','A','S','D',VK_LBUTTON,VK_RBUTTON,'Q'}},
	{{VK_UP,VK_LEFT,VK_DOWN,VK_RIGHT,'Z','X',VK_SPACE},{'W','A','S','D','I','O','P'}}};
#else
	short ctrl_preset[2][2][CTRLSIZE]={
	{{VK_UP,VK_LEFT,VK_DOWN,VK_RIGHT,VK_OEM_COMMA,VK_OEM_PERIOD,VK_SPACE},{SDL_SCANCODE_W,'A','S','D',VK_LBUTTON,VK_RBUTTON,'Q'}},
	{{VK_UP,VK_LEFT,VK_DOWN,VK_RIGHT,'Z','X',VK_SPACE},{'W','A','S','D','I','O','P'}}};
#endif

struct Player plr[2];
long long tick=0;




int main()
{
	


	char state=RESET;
	init(plr,&screen,screendims);
	short score[2]={0,0};
	
	for(tick=0;;tick++){//game loop ticks are counted just cause
		switch(state){
			case EXIT_APP:
				deinit(plr,&screen,screendims);
				exit(0);
			break;
			case PLR_L1:
			case PLR_L2:
				score[!(state-1)]++;//(in this situation),states holds index of player that won, it is(1-start) thus minus 1, and not to inc winners score
			case RESET:
				makenewgame(plr,screen,screendims);
				tick=0;
			break;	
		}
		state=gamestep(plr);
		render_game(plr,screen,screendims,playerN);
		print(plr,screen,screendims);//prints grid and next block
	}
	return 0;
}
#define XDIMS 0
#define YDIMS 1
void settings(struct Player *plr)
{
	unsigned char griddims[2][NGRID_DIMS]={{6,10,15,17,20},{7,10,15,20,25}};
	short i,pl_i,c=0;
	initscreen(screen,screendims,0,0);
	do{
		for(pl_i=0;pl_i<playerN;pl_i++)
			get_inp(&plr[pl_i].input,&plr[pl_i].previnput,plr[pl_i].ctrl,CTRLSIZE,0);//get input
		if(INPUTPRESSED(UP,plr[0].input,plr[0].previnput))//player 1 controls  cursor
			c=c>0?c-1:MENU2CHOICES-1;
		if(INPUTPRESSED(DOWN,plr[0].input,plr[0].previnput))//player 1 controls  cursor
			c=(c+1)%MENU2CHOICES;
		for(pl_i=0;pl_i<playerN;pl_i++){
			if(plr[pl_i].input&RIGHT){
				if(c==CURSR_LV && plr[pl_i].level<MAXLEVEL)
					plr[pl_i].level++;
				if(c==CURSR_CTRL && GET_CTRL(plr[pl_i].flags)<NCTRL-1){ 
					SET_CTRL(plr[pl_i].flags,GET_CTRL(plr[pl_i].flags)+1 %NCTRL);
					plr[pl_i].ctrl=ctrl_preset[GET_CTRL(plr[pl_i].flags)][pl_i];
				}
				if(c==CURSR_DIMX && GET_GSX(plr[pl_i].flags)<NGRID_DIMS-1)  
					SET_GSX(plr[pl_i].flags,GET_GSX(plr[pl_i].flags)+1);
				if(c==CURSR_DIMY && GET_GSY(plr[pl_i].flags)<NGRID_DIMS-1)  
					SET_GSY(plr[pl_i].flags,GET_GSY(plr[pl_i].flags)+1);
			}
			if(plr[pl_i].input&LEFT){
				if(c==CURSR_LV && plr[pl_i].level>0)
					plr[pl_i].level--;
				if(c==CURSR_CTRL && GET_CTRL(plr[pl_i].flags)>0){
					SET_CTRL(plr[pl_i].flags,GET_CTRL(plr[pl_i].flags)-1 );
					plr[pl_i].ctrl=ctrl_preset[GET_CTRL(plr[pl_i].flags)][pl_i];
				}
				if(c==CURSR_DIMX && GET_GSX(plr[pl_i].flags)>0)  
					SET_GSX(plr[pl_i].flags,GET_GSX(plr[pl_i].flags)-1);
				if(c==CURSR_DIMY && GET_GSY(plr[pl_i].flags)>0)  
					SET_GSY(plr[pl_i].flags,GET_GSY(plr[pl_i].flags)-1);
			}
		}
		render_settings(plr,screen,screendims,playerN,c);
		print(plr,screen,screendims);
		SLEEP(1000000/(FPS/6));
	}while(!(GetAsyncKeyState(VK_RETURN)));
	for(pl_i=0;pl_i<playerN;pl_i++){
		plr[pl_i].ticks_per_drop=FPS/(plr[pl_i].level+1);//the value carried before is an index, we put an actual speed value now
		plr[pl_i].gridsize.x=griddims[XDIMS][GET_GSX(plr[pl_i].flags)];
		plr[pl_i].gridsize.y=griddims[YDIMS][GET_GSY(plr[pl_i].flags)];
		if(plr[pl_i].flags & GRID_MALLOCED){
			free(plr[pl_i].grid);
			free(plr[pl_i].grid_info);
		}
		!(plr[pl_i].grid=malloc(plr[pl_i].gridsize.x*sizeof(long  long)))?printf("Malloc fail(grid )"),exit(1):0;
		!(plr[pl_i].grid_info=malloc(plr[pl_i].gridsize.x*plr[pl_i].gridsize.y*sizeof(char)))?printf("Malloc fail(grid_info )"),exit(1):0;
	}
	
}
void makenewgame(struct Player *plr,struct Screen scr,struct coord2D dims)
{
	int pl_i,i,r;
	settings(plr);	
	initscreen(screen,dims,0,0);
	plr[0].r_seed=plr[1].r_seed=time(NULL);
	srand(plr[0].r_seed);
	for(pl_i=0;pl_i<playerN;pl_i++){
		initplr(plr,pl_i);
	}
	return ;	
}
void init(struct Player *plr,struct Screen *scr,struct coord2D dims)
{
	short i;
	plr[0].gfx_block=0x2593;//0x2593
	plr[0].gfx_backround=0x2588;
	plr[0].level=0;
	plr[0].ticks_per_drop=FPS;//TICKS_PER_DROP;
	plr[0].flags=0;//flags holds player settings
	plr[0].gridsize.x=10;
	plr[0].gridsize.y=20;
	plr[1]=plr[0];
	plr[0].ctrl=ctrl_preset[SINGLE_KEYBOARD_CTRL][0];//plr.ctrl is a pointer pointing to the array of ctrls for single keyboard of player 1
	plr[1].ctrl=ctrl_preset[SINGLE_KEYBOARD_CTRL][1];
	
	scr->characters=malloc(sizeof(wchar_t)*dims.x*dims.y);
    scr->colors	 =malloc(sizeof(short)*dims.x*dims.y);
    !(scr->characters &&scr->colors)?printf("SCREEN MALLOC ERROR"),exit(0):0;
	initscreen(*scr,dims,0,0);
	
	do{//menu to choose mode

		//GET_INPUT requires that plr.ctrl array is inittialised with valid characters
		get_inp(&plr[0].input,&plr[0].previnput,plr[0].ctrl,CTRLSIZE,0);//the input for deciding is found on player one, thus the up and down arrow keys
		if(INPUTPRESSED(UP|DOWN,plr[0].input,plr[0].previnput))
			playerN= !(playerN-1)+1;
		render_title(plr,*scr,dims,playerN);
		print(plr,*scr,dims);
	}while(!INPUTPRESSED(PAUSE,plr[0].input,plr[0].previnput));
	//plr flag gets proccesed at settings(),
	SET_CTRL(plr[0].flags,SINGLE_KEYBOARD_CTRL);//flag proccesed in function settings()
	SET_GSX(plr[0].flags,1);//gridsize.x=10 flag proccesed in function settings()
	SET_GSY(plr[0].flags,3);//gridsize.y=20 flag proccesed in function settings()
	plr[1].flags=plr[0].flags;
	settings(plr);	
	return;
}

char gamestep(struct Player *plr)
{
	short pl_i,clearlines;//pl_i:player index
	short i,loss;//general purpose variables 
	clock_t p1=0,waittime;
	
	p1=clock();
	for(pl_i=0;pl_i<playerN;pl_i++){
		get_inp(&plr[pl_i].input,&plr[pl_i].previnput,plr[pl_i].ctrl,CTRLSIZE,0);
		if(plr[pl_i].input&PAUSE)
		{
			if(pause()==RESET);
				return RESET;
		}
	}
	for(pl_i=0;pl_i<playerN;pl_i++){
		for(i=0;i<N_TMR;i++){
			if(plr[pl_i].tmr[i]>0 && i!=ITK_COYTF)//Chaioty frame timers supposed to decrease only when block is touching ground or block
				plr[pl_i].tmr[i]--;
		}		
		if( ( ( (plr[pl_i].input&RIGHT )&&plr[pl_i].tmr[ITK_X]==0)||INPUTPRESSED(RIGHT,plr[pl_i].input,plr[pl_i].previnput))&&plr[pl_i].pos.x+plr[pl_i].blocksize.x<plr[pl_i].gridsize.x&&isblockfitting(plr[pl_i],+1,0)){
			plr[pl_i].pos.x++;
			plr[pl_i].tmr[ITK_X]=TICKS_PER_X;
			
			plr[pl_i].ghostpos.x=plr[pl_i].pos.x;
			for(i=0;i<plr[pl_i].gridsize.y-plr[pl_i].pos.y-plr[pl_i].offset.y-plr[pl_i].blocksize.y&& isblockfitting(plr[pl_i],0,i+1);i++);
	    	plr[pl_i].ghostpos.y=plr[pl_i].pos.y+i;
		}		 	  
		if ( ( ( (plr[pl_i].input&LEFT  )&&plr[pl_i].tmr[ITK_X]==0)||INPUTPRESSED(LEFT,plr[pl_i].input,plr[pl_i].previnput)) &&plr[pl_i].pos.x>0&&tick%TICKS_PER_X==0&&isblockfitting(plr[pl_i],-1,0)){
			plr[pl_i].pos.x--;
			plr[pl_i].tmr[ITK_X]=TICKS_PER_X;
			
			plr[pl_i].ghostpos.x=plr[pl_i].pos.x;
			for(i=0;i<plr[pl_i].gridsize.y-plr[pl_i].pos.y-plr[pl_i].offset.y-plr[pl_i].blocksize.y&& isblockfitting(plr[pl_i],0,i+1);i++);
	    	plr[pl_i].ghostpos.y=plr[pl_i].pos.y+i;
		}

		if(plr[pl_i].tmr[ITK_DROP]==0||(( (plr[pl_i].input&DOWN )&&plr[pl_i].tmr[ITK_INPY]==0)||
		INPUTPRESSED(DOWN,plr[pl_i].input,plr[pl_i].previnput))){
		//if block isnt goind out of bounds and fits in position (x,y+1) then increas depth
			if(plr[pl_i].pos.y+plr[pl_i].blocksize.y+plr[pl_i].offset.y<plr[pl_i].gridsize.y && isblockfitting(plr[pl_i],0,+1)){
				plr[pl_i].pos.y++;
				//get ghostpos
				for(i=0;i<plr[pl_i].gridsize.y-plr[pl_i].pos.y-plr[pl_i].offset.y-plr[pl_i].blocksize.y&& isblockfitting(plr[pl_i],0,i+1);i++);
	    		plr[pl_i].ghostpos.y=plr[pl_i].pos.y+i;
				
				plr[pl_i].tmr[ITK_COYTF]=CHAIOTYFRAMES;
				plr[pl_i].tmr[ITK_INPY]=TICKS_PER_INPY;
				plr[pl_i].tmr[ITK_DROP]=plr[pl_i].ticks_per_drop;
			}
			else if(plr[pl_i].tmr[ITK_COYTF]>0)
				plr[pl_i].tmr[ITK_COYTF]--;
			else{
				placeBlock(plr[pl_i]);	
				if(loss=clearblc(plr,pl_i))
					return loss;//return index of loser(1 or 2)
			}
		}
		if(INPUTPRESSED(UP,plr[pl_i].input,plr[pl_i].previnput)){//hard drop
			plr[pl_i].pos.y=plr[pl_i].ghostpos.y;
			placeBlock(plr[pl_i]);	
			if(loss=clearblc(plr,pl_i))
					return loss;
		}
		
		if(INPUTPRESSED(FLIPL,plr[pl_i].input,plr[pl_i].previnput)^//if only flip_left or only flip_right is pressed but not held
		   INPUTPRESSED(FLIPR,plr[pl_i].input,plr[pl_i].previnput))
			tryflip(&plr[pl_i]);
	}
	waittime=1000000/FPS -((clock()-p1)*1000);
	if(waittime>0)
		usleep(waittime);
	return CONTI;
}
int clearblc(struct Player *plr,short pl_i)
{
	char a,b;
	short ccctrl[2]={'R'};
	int i,r,clearlines;
	clearlines=tryclearblock(plr[pl_i]); 
	if(clearlines>0){ 
		plr[pl_i].combo+=clearlines; 
	} 
	else{ 
		plr[!pl_i].garbg+=plr[pl_i].combo>1?plr[pl_i].combo-2:0; 
		plr[pl_i].combo=0; 
	} 
	if(clearlines>2) 
		plr[!pl_i].garbg+=1<<clearlines-2; 
	plr[pl_i].cll_to_lvup-=clearlines; 
	if(plr[pl_i].cll_to_lvup<=0){ 
		plr[pl_i].level++;	 
		plr[pl_i].cll_to_lvup=CLEARLINES_TO_LV_UP; 
		plr[pl_i].ticks_per_drop=FPS/(plr[pl_i].level+1); 
	} 
	plr[pl_i].score+=(plr[pl_i].level+1)*(clearlines==0?0: clearlines==1?40: clearlines==2?10: clearlines==3?300:1200)+(plr[pl_i].combo*plr[pl_i].level*50); 
	for(i=0;i<plr[pl_i].gridsize.x&&plr[pl_i].grid[i]==0;i++); 
	plr[pl_i].score+=  i==plr[pl_i].gridsize.x?(plr[pl_i].level+1)*2000:0; 
	plr[pl_i].tmr[ITK_X]=TICKS_PER_X; 
    plr[pl_i].tmr[ITK_COYTF]=CHAIOTYFRAMES; 
	plr[pl_i].tmr[ITK_INPY]=TICKS_PER_INPY; 
	plr[pl_i].tmr[ITK_DROP]=plr[pl_i].ticks_per_drop; 
	plr[pl_i].pos.x=(plr[pl_i].gridsize.x/2); 
	plr[pl_i].pos.y=0; 
	plr[pl_i].current_block=plr[pl_i].next_block; 
	plr[pl_i].block_info=plr[pl_i].next_info; 
	plr[pl_i].blockbag= plr[pl_i].blockbag==0?127:plr[pl_i].blockbag; 
	for(r=my_rand(&plr[pl_i].r_seed)%BLOCKCOUNT;(plr[pl_i].blockbag&127)!=0 && !(plr[pl_i].blockbag & (1<<r));r=(r+1)%BLOCKCOUNT); 
	plr[pl_i].blockbag&=~(1<<r); 
	plr[pl_i].next_block=blocks[r]; 
	plr[pl_i].next_info=blocks_colors[r]; 
	proccessblock(&plr[pl_i]); 
	if(plr[pl_i].garbg>0){ 
		placeGarbage(plr[pl_i]); 
		plr[pl_i].garbg=0; 
	} 
	for(i=0;i<plr[pl_i].gridsize.y-plr[pl_i].pos.y-plr[pl_i].offset.y-plr[pl_i].blocksize.y&& isblockfitting(plr[pl_i],0,i+1);i++); 
	plr[pl_i].ghostpos.y=plr[pl_i].pos.y+i; 
    if(!isblockfitting(plr[pl_i],0,0)){/*CheckIf Player Lost*/ 
    		placeBlock(plr[pl_i]); 
    		render_game(plr,screen,screendims,playerN); 
			initscreen(screen,screendims,COORD(0,5,screendims.x),0); 
			swprintf_s(&screen.characters[COORD(0,6,screendims.x)],70,L"P%u Lost in %ds ",pl_i+1,tick/FPS); 
			for(i=0;i<playerN;i++) 
				swprintf_s(&screen.characters[COORD(15+ i*18,6,screendims.x)],30,L"P%dScore:%d ",i+1,plr[i].score); 
			swprintf_s(&screen.characters[COORD(0,7,screendims.x)],30,L"Press R to Reset "); 
			print(&plr[pl_i],screen,screendims); 
			while(!get_inp(0,0,ccctrl,1,0x1)); //while '/' is not pressed
			return pl_i+1;//player that lost 
	}
	return CONTI;//(continue normally)
}
void deinit(struct Player *plr,struct Screen *scr,struct coord2D dims)
{
	int i;
	free(scr->characters);
	free(scr->colors);
	for(i=0;i<playerN;i++)
	{
		free(plr[i].grid);	
	}
}
void initplr(struct Player *plr,short pl_i)
{
	int i,r;
	plr[pl_i].tmr[ITK_X]=TICKS_PER_X;
	plr[pl_i].tmr[ITK_COYTF]=CHAIOTYFRAMES;
	plr[pl_i].tmr[ITK_INPY]=TICKS_PER_INPY;
	plr[pl_i].tmr[ITK_DROP]=plr[pl_i].ticks_per_drop;
	plr[pl_i].score=0;
	plr[pl_i].combo=0;
	plr[pl_i].garbg=0;
	plr[pl_i].cll_to_lvup=CLEARLINES_TO_LV_UP;
	initarr(plr[pl_i].grid,'l',plr[pl_i].gridsize.x,0);
	initarr(plr[pl_i].grid_info,'c',plr[pl_i].gridsize.x*plr[pl_i].gridsize.y,WHITE);
	initarr(plr[pl_i].tmr,'c',N_TMR,0);
	plr[pl_i].pos.x=(plr[pl_i].gridsize.x>>1);
	plr[pl_i].pos.y=0;
	
	plr[pl_i].blockbag=127;
	r=my_rand(&plr[pl_i].r_seed)%BLOCKCOUNT;
	plr[pl_i].blockbag&=~(1<<r);
	plr[pl_i].current_block=blocks[r];
	plr[pl_i].block_info=blocks_colors[r];
	for(r=my_rand(&plr[pl_i].r_seed)%BLOCKCOUNT;(plr[pl_i].blockbag&127)!=0 && !(plr[pl_i].blockbag & (1<<r));r=(r+1)%BLOCKCOUNT);
	plr[pl_i].blockbag&=~(1<<r);
	plr[pl_i].next_block=blocks[r];
	plr[pl_i].next_info=blocks_colors[r];
	proccessblock(&plr[pl_i]);
}
char pause()
{
	char inp;
	short cctrl[2]={ESC,'6'};
	initscreen(screen,screendims,0,screendims.x-1);
	swprintf_s(screen.characters,70,L"PAUSE - Press ESC to exit - Press 6 to reset");
	print(plr,screen,screendims);
	while((inp=get_inp(0,0,cctrl,2,0x1))&0x1)//0x1 mask for ESC
		if(inp&0x2)//0x2 mask for character:'6'
			return RESET;
	initscreen(screen,screendims,0,screendims.x-1);
	return CONTI;
}
short get_inp(char *ctrlm,char *prvm,short *ctrl,short ctrlN,short arepressedmask)
{
	char inp;
	short i;
	for(i=0,inp=0;i<ctrlN;i++)
		inp|=(GetAsyncKeyState(ctrl[i]) && 1)<<i;
	if(prvm!=0 && ctrlm!=0){
		*prvm=*ctrlm;
		*ctrlm=inp;
	}
	return inp & arepressedmask;
}