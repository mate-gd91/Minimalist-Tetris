#define CONTI 0
#define PLR_L1 1
#define PLR_L2 2
#define RESET 3
#define EXIT_APP 4

#define WIN
#ifdef WIN
	#define SLEEP(time_ms) usleep((time_ms))
#else
	#define SLEEP(time_ms) lin_usleep((time_ms))
#endif
#define FPS 60
#define CLEARLINES_TO_LV_UP 10

#define BLOCKCOUNT 7
#define J 275 
#define T 39
#define Z 561
#define I 8738
#define O 51
#define L 1094
#define S 306
// index for tick_timer
#define N_TMR 4
#define ITK_COYTF 0
#define ITK_X 1
#define ITK_INPY 2

#define TICKS_PER_X (FPS/15)//cooldown for  player pushing it left right
#define TICKS_PER_INPY (FPS/15)//cooldown for  player pushing it down
#define CHAIOTYFRAMES (FPS/10)//timer for before player blocks to be placed

#define ITK_DROP 3

#define CYAN 11
#define YELLOW 14
#define FOUX  13
#define ORANGE 12
#define GREEN 2
#define RED 4
#define DARKBLUE 1
#define WHITE 7

#define CTRLSIZE 7
#define UP 1
#define LEFT 2
#define DOWN 4
#define RIGHT 8
#define FLIPL 16
#define FLIPR 32
#define PAUSE 64

#define HIGHSCORECOUNT 10
#define HIGHSCORENAMEMAX 10

//asci char 
#define ESC 27//esc character code in asci
#define CR 13//carriage return

#define MAX(a,b) ((a)>(b)?(a):(b))
#define COORD(x,y,xsize) (((y)*(xsize))+(x))//used for 1d arrays that are used as 2d arrays, gets x y and max size of line and returns an index for the 1d array
//functions and paremeters to edit plr.flag
#define POS_CTRL 0
#define BLEN_CTRL 1
#define POS_IGSX 1  //IGSX=index gridsize x 
#define BLEN_IGSX 3 //IGSX=index gridsize x 
#define POS_IGSY 4  //IGSX=index gridsize y 
#define BLEN_IGSY 3 //IGSX=index gridsize y
#define GRID_MALLOCED 0x80
#define MASK(startpos,length) (~(~0<<(length))<<(startpos))
#define GET_BITS(scource,startpos,length) (((scource)&MASK(startpos,length))>>(startpos))
#define SET_BITS(target,scource,startpos,length) target=((target)&(~MASK(startpos,length)) ) | ((scource & MASK(0,length))<<(startpos))
#define GET_CTRL(flag) GET_BITS(flag,POS_CTRL,BLEN_CTRL)
#define SET_CTRL(flag,preset) SET_BITS(flag,preset,POS_CTRL,BLEN_CTRL)
#define GET_GSX(flag) GET_BITS(flag,POS_IGSX,BLEN_IGSX)
#define SET_GSX(flag,preset)  SET_BITS(flag,preset,POS_IGSX,BLEN_IGSX)
#define GET_GSY(flag) GET_BITS (flag,POS_IGSY,BLEN_IGSY)
#define SET_GSY(flag,preset) SET_BITS(flag,preset,POS_IGSY,BLEN_IGSY)

#define NCTRL 2
#define SINGLE_KEYBOARD_CTRL 0
#define MULTI_KEYBOARD_CTRL 1
#define MAXLEVEL 20//max settings level, in gamelpay a skilled player(nope a TAS ) can go beyond that
#define NGRID_DIMS 5

#define ERR_MALLOC_FAIL 123
struct coord2D{
	short x,y;
};


#define MENU2CHOICES 4
#define CURSR_LV 0
#define CURSR_DIMX 1
#define CURSR_DIMY 2
#define CURSR_CTRL 3

struct Player{
	char blockbag,input,previnput,chaiotyframes,cll_to_lvup,flags,garbg;
	char *grid_info;
	char tmr[N_TMR];//timers
	wchar_t gfx_block,gfx_backround;//gfx for the 4 cardinal directions
	short ticks_per_drop;
	unsigned short dim,*ctrl,current_block,next_block,level,combo;
	struct coord2D pos,blocksize,gridsize,offset,ghostpos;
	unsigned int r_seed;
	unsigned long long block_info,next_info;
	unsigned long long *grid,cont[4],score;//cont is where the tetronimo currently falling its placed, because it long long it can have height up to 64 and length of 4 thus 4*64 practically it though its 4*4
};
struct Screen{
    wchar_t  *characters;
    short *colors;
};
struct HighScore{
	wchar_t name[HIGHSCORENAMEMAX+1];
	unsigned int score;
};
//#define DEB 1
