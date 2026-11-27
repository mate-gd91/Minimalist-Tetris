//nightly 2
#include"output.h"
void render_game(struct Player *plr,struct Screen screen,struct coord2D dims,short playerN)
{
	unsigned char color;
	unsigned long mask,blockcolumn=0;
	short i,x,y,pl_i,screenpos,gridpos,ghost_depth_offset;
	const  short p2offset=plr[0].gridsize.x+6;//4 is the amount of characters to print next blocks, the extra 2 is for there to be a gap between grid and next block
	for(pl_i=0;pl_i<playerN;pl_i++){//P is in main
		ghost_depth_offset=plr[pl_i].ghostpos.y-plr[pl_i].pos.y;
		for(x=0,mask=1;x<plr[pl_i].gridsize.y;mask<<=1,x++){//print x bits
			for(y=0;y<plr[pl_i].gridsize.x;y++){//in line of gsize bytes;
				if((y>=plr[pl_i].pos.x)&&(y<plr[pl_i].pos.x+plr[pl_i].blocksize.x)){
					gridpos=y-plr[pl_i].pos.x+plr[pl_i].offset.x;
					blockcolumn=plr[pl_i].cont[gridpos]<<plr[pl_i].pos.y+plr[pl_i].offset.y>>plr[pl_i].offset.y;//discussed below
				}
				else  
					blockcolumn=0;
				if((blockcolumn|(blockcolumn<<ghost_depth_offset)) & (1<<x))
					color=plr[pl_i].block_info;
				else{
					gridpos=COORD(y,x,plr[pl_i].gridsize.x);
					color= plr[pl_i].grid_info[gridpos];
				}
				screenpos= COORD(y+pl_i*p2offset,x,dims.x);//
				screen.characters[screenpos]=(mask&(plr[pl_i].grid[y]|blockcolumn)?plr[pl_i].gfx_block:plr[pl_i].gfx_backround);
				screen.colors[screenpos]=color;
			}
		}
		for(x=0,mask=1;x<16;mask<<=1,x++){
			screenpos=COORD((x%4)+plr[pl_i].gridsize.x+1+pl_i*p2offset,x>>2,dims.x);//COORD(x,y,xSIZE)
			screen.characters[screenpos]= mask&plr[pl_i].next_block? plr[pl_i].gfx_block:plr[pl_i].gfx_backround;
			screen.colors[screenpos]=mask&plr[pl_i].next_block?plr[pl_i].next_info:WHITE;
		}
		//score
		screenpos=COORD(pl_i*p2offset,plr[pl_i].gridsize.y,dims.x);
		swprintf_s(screen.characters+screenpos,10,L"%08u",plr[pl_i].score);
		//level
		screenpos=COORD(pl_i*p2offset,plr[pl_i].gridsize.y+1,dims.x);
		swprintf_s(screen.characters + screenpos,20,L"Level:%02u ",plr[pl_i].level);
		//swprintf_s(screen.characters + screenpos+10 ,20,L"gb:%d ",plr[pl_i].garbg);
	}
}
void render_title(struct Player *plr,struct Screen screen,struct coord2D dims,short playerN)
{
	int x,y,i,spos,is2plr=playerN-1;
	CONST wchar_t MSG_TITLE_LOGO[7][60]=
	{L"+++++  +++++  +++++   +++    +  +++++"
	,L"  +    +        +     +  +   +   +   "
	,L"  +    +        +     +  +   +    +  "
	,L"  +    ++++     +     +++    +     + "
	,L"  +    +        +     +      +    +  "
	,L"  +    +        +     +      +   +   "
	,L"  +    +++++    +     +      +  +++++"};
	for(i=0;i<7;i++){
		spos=COORD(0,i,dims.x);
		swprintf_s(screen.characters+spos,55,MSG_TITLE_LOGO[i]);
	}
	for(y=0;y<7;y++){
		for(x=0;x<56;x++)
		{
			spos=COORD(x,y,dims.x);
			if(screen.characters[spos]=='+'){
				screen.colors[spos]=RED;
				screen.characters[spos]=0x2588;
			}
			
			
		}
	}
	for(i=0;i<2;i++){
		spos=COORD(10,i+8,dims.x);
		swprintf_s(screen.characters+spos,25,L"%c %d Player Game",is2plr==i?'*':' ',i+1);
	}
	spos=COORD(8,12,dims.x);
	swprintf_s(screen.characters+spos,50,L"Press SPACE to confirm and Arrows to select ");
}

void render_settings(struct Player *plr,struct Screen screen,struct coord2D dims,short playerN,short cursorpos)
{
	int x,y,pl_i,spos,i;
	const wchar_t ctrl_act[CTRLSIZE][7]={L"UP",L"LEFT",L"DOWN",L"RIGHT",L"FLIPL",L"FLIPR",L"PAUSE"};
	const short p2offset=2;
	
	initscreen(screen,dims,0,0);
	for(pl_i=0;pl_i<playerN;pl_i++)
	{
		//level
		spos=COORD(0,pl_i*p2offset,dims.x);
		swprintf_s(screen.characters+spos,60,L" Level:- - - - - - - - - - = = = = = = = = = = ≡ ",plr[pl_i].level);
		screen.characters[spos]= cursorpos==CURSR_LV?'*':' ';
		spos+=7+plr[pl_i].level*2;// "*Level:" is 7 characters, and each dash is a 1 char apart thus spos now points at levelnth -
		screen.characters[spos]=plr[pl_i].level>9?'!':'V';  
		screen.colors[spos]=RED;
		spos=COORD(7,pl_i*p2offset + 1,dims.x);//7 is the pos where - start to be printed
		swprintf_s(screen.characters+spos,60,L"0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0");
		//gridsize
		//x
		spos=COORD(0,playerN==1?4:6+pl_i*(p2offset-1),dims.x);//5,7,10,13,15},{7,10,15,20,25
		swprintf_s(screen.characters+spos,60,L" X GRIDSIZE:-06 -10 -15 -17 -20");
		screen.characters[spos]= cursorpos==CURSR_DIMX?'*':' ';
		for(i=0;i<NGRID_DIMS;i++)//color the dash
			screen.colors[spos+13+i*4]=i==GET_GSX(plr[pl_i].flags)?RED:WHITE;//by looking at swprintf_s we see that - is 13th character and that its dash 4 characters apart
		//y
		spos=COORD(0,playerN==1?7:9+pl_i*(p2offset-1),dims.x);
		swprintf_s(screen.characters+spos,60,L" Y GRIDSIZE:-07 -10 -15 -20 -25");
		screen.characters[spos]= cursorpos==CURSR_DIMY?'*':' ';
		for(i=0;i<NGRID_DIMS;i++)//color the dash
			screen.colors[spos+13+i*4]= i==GET_GSY(plr[pl_i].flags)?RED:WHITE;//by looking at swprintf_s we see that - is 13th character and that its dash 4 characters apart
		//ctrl preset
		spos=COORD(0,playerN==1?10:13+ pl_i*p2offset,dims.x);
		swprintf_s(screen.characters+spos,30,L" Control Preset:");
		screen.characters[spos]= cursorpos==CURSR_CTRL?'*':' ';
		for(i=0;i<NCTRL;i++)
		{
			spos=COORD(16+i*2,playerN==1?10:13+ pl_i*p2offset,dims.x);
			swprintf_s(screen.characters+spos,8,L"%d",i+1);
			screen.colors[spos]= i==GET_CTRL(plr[pl_i].flags)?RED:WHITE;
		}
		for(i=0;i<CTRLSIZE;i++)
		{
			spos=COORD(i*17,playerN==1?11:14+ pl_i*p2offset,dims.x);
			swprintf_s(screen.characters+spos,8,L"%s=",ctrl_act[i],plr[pl_i].ctrl[i]);
			spos+=6;
			switch(plr[pl_i].ctrl[i]){
				case VK_UP:swprintf_s(screen.characters+spos,10,L"UP_ARR");break;
				case VK_LEFT:swprintf_s(screen.characters+spos,10,L"LEFT_ARR");break;
				case VK_DOWN:swprintf_s(screen.characters+spos,10,L"DOWN_ARR");break;
				case VK_RIGHT:swprintf_s(screen.characters+spos,10,L"RIGHT_ARR");break;
				case VK_SPACE:swprintf_s(screen.characters+spos,10,L"SPACE");break;
				case VK_OEM_COMMA:screen.characters[spos]=',';break;
				case VK_OEM_PERIOD:screen.characters[spos]='.';break;
				case VK_LBUTTON:swprintf_s(screen.characters+spos,8,L"LCLICK");break;
				case VK_RBUTTON:swprintf_s(screen.characters+spos,8,L"RCLICK");break;
				default:
					screen.characters[spos]=plr[pl_i].ctrl[i];
			}
		}
		
	}
	spos=COORD(0,playerN==1?17 :18,dims.x);
	swprintf_s(screen.characters+spos,30,L"Press Enter to start Game");
}
void initscreen(struct Screen screen,struct coord2D dims,short start,short end)
{
	int i,j,pos;
	if(end==0)
		end=COORD((dims.x-1),(dims.y-1),dims.x);
	for(i=start;i<end;i++){
			screen.characters[i]=' ';
			screen.colors[i]=WHITE;
	}
}
void set_cursor_off()
{
    HANDLE hStdOut = NULL;
    CONSOLE_CURSOR_INFO curInfo;

    hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleCursorInfo(hStdOut, &curInfo);
    curInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hStdOut, &curInfo);
}
#ifdef DEB
void print(struct Player *plr,struct Screen screen,struct coord2D dims)
{

	int i,j,pos;
	for(i=0;i<dims.y;i++){
		for(j=0;j<dims.x;j++)
		{
			pos=COORD(j,i,dims.x);
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),screen.colors[pos]);
			putchar(screen.characters[pos]);
		}
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),WHITE);
		putchar('\n');	
	}
	gxy(0,0);
}

void gxy(int y,int x)//this function is also redundant without a normal console
{
	int a;
	COORD coord;
	coord.X=x;
	coord.Y=y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),coord);
}
void printline(char *str,int s)
{
	int i;
	for(i=0;i<s && str[i]!='\0';i++)
		putchar(str[i]);
	for(i=s-i;i>=0;i--)
		putchar(' ');	
}
#else
HANDLE hConsole;
DWORD dwBytesWritten=0,dwAttributesWritten=0;
void print(struct Player *plr,struct Screen screen,struct coord2D dims)
{
	int i,j,pos,pl_i;
	COORD start={0,0};
	static short console_allocated=0;
	if(console_allocated==0){
		hConsole = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
		SetConsoleActiveScreenBuffer(hConsole);
    	console_allocated=1;
	}
	WriteConsoleOutputAttribute(hConsole, screen.colors,dims.x*dims.y, start,&dwAttributesWritten);
    WriteConsoleOutputCharacterW(hConsole, screen.characters,dims.x*dims.y, start,&dwBytesWritten);
}
void getline(void *str,int s,char type,short x,short y)//this exists for when we cant use tradiction like fgets due to not having a  console where characters are outputed via putchar
{
	COORD pos={x,y};
	int i,c;
	for(i=0;i<s;)
	{
		c=getch();
		if(c=='\b'&&i>0){
			if(type='w'){
				*(wchar_t*)str=0;
				str+=sizeof(wchar_t);
			}
			else{
				*(char*)str=0;
				str+=sizeof(char);
			}
			pos.X--;
			i--;
			SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),pos);
			putchar(' ');
			str-=type='w'?sizeof(wchar_t):sizeof(char);
		}
		else if(isgraph(c)){
			if(type='w'){
				*(wchar_t*)str=c;
				str+=sizeof(wchar_t);
			}
			else{
				*(char*)str=c;
				str+=sizeof(char);
			}
			putchar(c);
			pos.X++;
			i++;
		}
		else if(c==CR&& i>0)
			break;	
	}
	if(type='w')
		*(wchar_t*)str='\0';
	else
		*(char*)str='\0';
}
#endif