#include"operations.h"
char isblockfitting(struct Player plr,short posoffx,short posoffy)
{
	int i;
	plr.pos.x+=posoffx;
	plr.pos.y+=posoffy;
	for(i=0;i<plr.blocksize.x &&!(plr.grid[i+ plr.pos.x] & ((plr.cont[i+plr.offset.x]<<plr.pos.y+plr.offset.y)>>plr.offset.y));i++)//while blockcolumn[i] not colliding with grid collumn continue
		;
	return i==plr.blocksize.x; // if i==size.x  then block fits
}
void proccessblock(struct Player *plr)
{

	short i,j,mask[3]={63624,65484,65534};
	/*get dimension(2*2|3*3|4*4)*/
    for(i=0;!(mask[i]&plr->current_block)&&i<3;i++);
    	plr->dim=4-i;
	for(i=0;i<4;i++)
		plr->cont[i]=0;
	/*partition block to cont*/
	for(i=0;i<4;i++){
		for(j=0;j<4;j++)
			plr->cont[i]|=isbit(plr->current_block,(i+1)+(4*j))<<j;
	}
	for(i=0;i<4 && !plr->cont[i]; i++);//get offset.x
	plr->offset.x=i;
    j=plr->offset.x;
	for(i=3;i>=0 && i!=j && ! (plr->cont[i]);i--);//get size.x
	plr->blocksize.x=i+1-j;
	for(j=i=0;i<4;i++)
        j|=plr->cont[i];//j is a mask composed of all bits contained in cont 0-3
    /*get offset.y*/
    for(i=0;i<4 && !isbit(j,i+1);i++);
    plr->offset.y=i;
    /*get size.y*/
    for(i=0;j;j>>=1,i++);
	plr->blocksize.y=i-(plr->offset.y);

}

unsigned short flip_left(unsigned short block,short dim)
{
	short i,j,pos0,pos1,k;
	unsigned short newblock=0;
	unsigned long  long new_info=0,temp,new_dir;
	/*flipblock*/
	for(i=0;i<dim;i++){
		for(j=0;j<dim;j++){
			pos0=COORD(dim-i,j,4);//pos of block after flip
			pos1=COORD(j,i,4);//pos of block after flip
			newblock|=isbit(block,pos0)<<pos1;//parameter in isbit() must be 1-start which pos0 is
		}
	}
	return newblock;
}
void placeBlock(struct Player plr)
{
	int i,j,gridpos,blockcolumn;
	long  long gridcolumn;
	for(j=0;j<plr.blocksize.x;j++){
		blockcolumn=(plr.cont[j+plr.offset.x]<<plr.pos.y+plr.offset.y)>>plr.offset.y;
		plr.grid[j+plr.pos.x]|=blockcolumn;
		for(i=plr.pos.y;i<plr.gridsize.y;i++){
			if(blockcolumn&(1<<i)){
				gridpos=COORD(j+plr.pos.x,i,plr.gridsize.x);
				plr.grid_info[gridpos]=plr.block_info;
			}
		}
	}
}

#define ROTS 11
void tryflip(struct Player *plr)
{
	struct coord2D temp,rot_offs[2][ROTS]={// can see that index 0 is x and 1 :-(x^(-1)) but nvm
		{
			{0,0},{+1,0},{-1,0},{+2,0 },{-2,0},
			{+2,-1},{+2,+1},{-2,-1},{-2,+1 },{+2,+2},
			{-2,-2}
		},
		{
			{0,0},{0,-1},{0,+1},{0,-2},{0,+2},
			{+1,+2},{-1,-2},{+1,+2},{+2,-1 },{-2,-2},
			{+2,+2}
		}
	};
	struct Player t_plr=*plr;
	unsigned short i,c,isvert;
	for(i=plr->input&FLIPL?1:3;i>0;i--){
		temp=t_plr.offset;
		t_plr.current_block=flip_left(t_plr.current_block ,t_plr.dim);
		proccessblock(&t_plr);//we need to proccess blocks to get offset
		t_plr.pos.x+=t_plr.offset.x - temp.x;//account for x offset(and only x not y)
	}
	proccessblock(&t_plr);
	while(t_plr.pos.x+t_plr.blocksize.x>t_plr.gridsize.x)
		t_plr.pos.x--;
	while(t_plr.pos.x<0)//due to accounting for offset.x in flips we need to check this unlike with y
		t_plr.pos.x++;
	while(t_plr.pos.y+t_plr.blocksize.y+t_plr.offset.y>t_plr.gridsize.y)
		t_plr.pos.y--;
	while(t_plr.pos.y+t_plr.offset.y<0)
		t_plr.pos.y++;
	isvert=t_plr.blocksize.x < t_plr.blocksize.y;//if block height >block length then block is vertical else its horizontal
	for(i=0;i<ROTS;i++){
		temp=rot_offs[isvert][i];
		if(0<=t_plr.pos.x+temp.x&&temp.x+ t_plr.pos.x+ t_plr.blocksize.x<=t_plr.gridsize.x &&
		0<=t_plr.pos.y+temp.y+t_plr.offset.y && t_plr.pos.y+temp.y  +t_plr.blocksize.y +t_plr.offset.y<=t_plr.gridsize.y	&&
		isblockfitting(t_plr,temp.x,temp.y))//we offset the value before thats why its 0 0 for arguments
			break;
	}
	if(i==ROTS){
		for(i=0;i<ROTS;i++){
			temp=rot_offs[!isvert][i];
			if(0<=t_plr.pos.x+temp.x&&temp.x+ t_plr.pos.x+ t_plr.blocksize.x<=t_plr.gridsize.x &&
			0<=t_plr.pos.y+temp.y+t_plr.offset.y && t_plr.pos.y+temp.y  +t_plr.blocksize.y +t_plr.offset.y<=t_plr.gridsize.y	&&
			isblockfitting(t_plr,temp.x,temp.y))//we offset the value before thats why its 0 0 for arguments
				break;
		}
	}
	if(i==ROTS)return;//all failed
	t_plr.pos.x+=temp.x;
	t_plr.pos.y+=temp.y;
	for(i=0;i<t_plr.gridsize.y - t_plr.pos.y - t_plr.blocksize.y-t_plr.offset.y&& isblockfitting(t_plr,0,i+1);i++)
		;
	t_plr.ghostpos.y=t_plr.pos.y+i;
	*plr=t_plr;
}

char tryclearblock(struct Player plr)
{
	unsigned long long rowmask;
	short i,j,x,y,clearedlines=0;
	const short depth=plr.pos.y+plr.offset.y;
	char islinefull=0;
	for(i=0,rowmask=~0;i<plr.gridsize.x;i++)
		rowmask&=plr.grid[i];//each bit of rowmask represents if a line is full, 1 for full 0 for not full
	// for(i=0;i<plr.gridsize.x;i++)rowmask&=plr.grid[i];
	for(y=0;y<plr.gridsize.y;y++){
		if(rowmask&(1<<y))
		{
			for(x=0;x<plr.gridsize.x;x++)movebits(&plr.grid[x],0,y-1,1);
			for(i=y;i>0;i--){
				for(x=0;x<plr.gridsize.x;x++)
					plr.grid_info[COORD(x,i,plr.gridsize.x)]=plr.grid_info[COORD(x,i-1,plr.gridsize.x)];
				
			}
			for(x=0;x<plr.gridsize.x;x++)
				plr.grid_info[COORD(x,0,plr.gridsize.x)]=WHITE;
			
			clearedlines++;
		}
	}
	return clearedlines;
}



void movebits(unsigned long  long *a,char posStart,char posEnd,char amount)
{//have not touched this code in so long dont quiet remember why it works just know that it probably does
    unsigned long  long tobemoved,temp=*a,mask;
    char dpos=posEnd-posStart +1;
    mask=(~((~0)<<dpos));
	tobemoved= (temp>>posStart) & mask;
	
	mask=(~((~0)<<dpos+1));
	temp&=~(mask<<posStart);                   
	
    temp|=(tobemoved<<posStart+amount);
	*a=temp;
	//if(dpos<0)dpos*=-1; //check out  dr mario to see how they fit
	/*if(amount<0){                                   
        amount*=-1;
        temp|=(tobemoved>>amount);
	}
    else*/
}
void initarr(void*pin,char type,short size,unsigned long  long initval)
{
	while(size){
		switch(type){
			case 's':
				*(short*)pin=initval;
				pin+=sizeof(short);
			break;
			case 'l':
				*(long  long*)pin=initval;
				pin+=sizeof(long  long);
			break;
			default:
				*(char*)pin=initval;
				pin+=sizeof(char);
		}
		size--;
	}
}


void insertsort(struct HighScore *pin,int size,int st)
{
    int i,j;
    struct HighScore temp;
    for(i=1;i<size;i++)
		for(j=i;pin[j-1].score>=1;j--){
			if(pin[i-1].score>pin[i].score){
				temp=pin[j];
				pin[j]=pin[j-1];
				pin[j-1]=temp;
			}
			else
				break;
		}
}
unsigned char isbit(unsigned long  long a,char pos)
{
	return a&(1<<(pos-1))?1:0;
}
long  long select_bits(long  long byte,int start,int  N)
{
    return (byte>>start)& (~((~0)<<N));
}
short Lsearch(short *pin,short size,short item)
{
	int i;
	for(i=0;i<size;i++)
		if(pin[i]==item)
			return i;
	return -1;
}
#define SWAP(var1,var2) var1+=var2,var2=var1-var2,var1-=var2;
void moveA(char *pin,int Str,int End,int Am)
{
    char *slc;
    if(Str>End)
        SWAP(Str,End);
    int i,Dist=End-Str +1;
    !(slc=malloc(sizeof(char)*Dist))?printf("MALLOC"),exit(0):0;
    for(i=0;i<Dist;i++){
        slc[i]=pin[Str+i];
        pin[Str+i]=0;
    }
    for(i=0;i<Dist;i++)
        pin[Str+Am+i]=slc[i];
    free(slc);
}
unsigned char countbits(unsigned long long byte)
{
    int i;
    for(i=0;byte!=0;i++)
        byte&= (byte-1);
    return i;
}
unsigned int my_rand(unsigned int *seed)
{
	//this function is a slightly modified version of one found in page 74 of "The C Programming lanuage 2nd Edition"
    *seed *=1103515245;//numbers are like that so every seed has big difference with eachother
    *seed +=12345;
    return (*seed>>15)%32768;

}
void placeGarbage(struct Player target)
{
	short hole_xpos=rand()%target.gridsize.x,x,y;
	char gbgN;
	for(gbgN=target.garbg;gbgN>0;gbgN--)
	{
		for(x=0;x<target.gridsize.x;x++)
		{
			target.grid[x]>>=1;
			target.grid[x]|= x!=hole_xpos?1<<(target.gridsize.y-1):0;
			for(y=0;y<target.gridsize.y-1;y++)
				target.grid_info[COORD(x,y,target.gridsize.x)]=target.grid_info[COORD(x,y+1,target.gridsize.x)];
			target.grid_info[COORD(x,target.gridsize.y-1,target.gridsize.x)]=WHITE;
		}
	}
}
