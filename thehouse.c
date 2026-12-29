//spinning cube, currently trying to fill the inside
// 1 0 0 cos 0 sin cos -sin 0
// 0 cos -sin 0 1 0 sin cos 0
// 0 sin cos -sin 0 cos 0 0 1
#include <stdio.h>
#include <unistd.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
typedef struct{
	float x;
	float y;
	float z;
} V3;

typedef struct{
	float x;
	float y;
} V2;
#define f 60
#define pi 3.14159265358979323
V3 init[2][2][2];
V3 points[2][2][2];
V2 convpo[2][2][2];
#define width 100
#define height 40
bool screen[width][height];
bool tween[width][height];//faces, not lines
float deg2rad(float ang){
	return (ang/180)*pi;
}

V2 proj(V3 a){ //convert 3d vector to place on screen
	a.z+=f;
	float x=(f*a.x)/a.z;
	float y=(f*a.y)/a.z;
	return (V2){x,y};
}

V3 calx(V3 a, float ang){ //calculate result of 
	ang=deg2rad(ang);
	a=(V3){a.x,(a.y*cos(ang)-a.z*sin(ang)),(a.y*sin(ang)+a.z*cos(ang))};
	return a;
}

V3 caly(V3 a, float ang){
	ang=deg2rad(ang);
	a=(V3){(a.x*cos(ang)+a.z*-1*sin(ang)),a.y,(a.x*sin(ang)+a.z*cos(ang))};
	return a;
}

V3 calz(V3 a, float ang){
	ang=deg2rad(ang);
	a=(V3){(a.x*cos(ang)+a.y*sin(ang)),(a.x*-1*sin(ang)+a.y*cos(ang)),a.z};
	return a;
}

void brensenham(V2 a,V2 b){
	int ax=roundf(a.x);
	int ay=roundf(a.y);
	int bx=roundf(b.x);
	int by=roundf(b.y);
	int dx=abs(bx-ax);
	int dy=-1*abs(by-ay);
	int sx= bx-ax<0 ? -1:1;
	int sy= by-ay<0 ? -1:1;
	int err=dx+dy;
	while(1){
		if(0<=ax&&ax<width&&0<=ay&&ay<height){
			screen[ax][ay]=true;
		}
		if(ax==bx&&ay==by){
			break;
		}
		int e2=err*2;
		if(e2>=dy){
			err+=dy;
			ax+=sx;
		}
		if(e2<=dx){
			err+=dx;
			ay+=sy;
		}	
	}	
}
int main(int argc, char *argv[]){
	if(!(argc==4)){
		printf("Invalid arg.! (width,d_angle,time)");
		return 1;
	}
	int wid=atoi(argv[1]);
	float ang=0;
	float dang=atoi(argv[2]);
	int time=atoi(argv[3]);
	int maxo=time+roundf(time*0.25); //max oscillation from time
	int mino=time-roundf(time*0.25);
	int curtime=time;
	int dtime=roundf(time*0.05);
	for(int i=0;i<2;i++){ //init points
		for(int j=0;j<2;j++){
			for(int k=0;k<2;k++){
				init[i][j][k]=(V3){wid,wid,wid};
				if(i==0){
					init[i][j][k].x=-wid;
				}
				if(j==0){
					init[i][j][k].y=-wid;
				}
				if(k==0){
					init[i][j][k].z=-wid;
				}
			}
		}
	}
	while(1){
		usleep(curtime*1000);
		curtime+=dtime;
		if(curtime>=maxo||curtime<=mino){
			dtime*=-1;
		}
		memset(screen,0,sizeof(screen));
		memset(tween,0,sizeof(tween)); //MY DUMBASS FORGOT TO MEMSET TWEEN
		printf("\033[2J\033[H");
		for(int i=0;i<2;i++){
			for(int j=0;j<2;j++){
				for(int k=0;k<2;k++){
					points[i][j][k]=calx(init[i][j][k],ang);
					points[i][j][k]=caly(points[i][j][k],ang);
					points[i][j][k]=calz(points[i][j][k],ang);
					convpo[i][j][k]=proj(points[i][j][k]);
					convpo[i][j][k]=(V2){convpo[i][j][k].x+roundf(width/2),convpo[i][j][k].y+roundf(height/2)};
				}
			}
		}
		ang+=dang;
		if(ang>=360){
			//ang-=360;
		}
		brensenham(convpo[0][0][0],convpo[1][0][0]);
		brensenham(convpo[1][0][0],convpo[1][1][0]);
		brensenham(convpo[1][1][0],convpo[0][1][0]);
		brensenham(convpo[0][1][0],convpo[0][0][0]);
		brensenham(convpo[0][0][0],convpo[0][0][1]);
		brensenham(convpo[0][0][1],convpo[1][0][1]);
		brensenham(convpo[1][0][1],convpo[1][1][1]);
		brensenham(convpo[1][1][1],convpo[0][1][1]);
		brensenham(convpo[0][1][1],convpo[0][0][1]);
		brensenham(convpo[1][0][1],convpo[1][0][0]);
		brensenham(convpo[1][1][1],convpo[1][1][0]);
		brensenham(convpo[0][1][1],convpo[0][1][0]);	
		for(int i=0;i<height;i++){
			for(int j=0;j<width;j++){ //check for each line of screen
				if(screen[j][i]){
					for(int k=j+1;k<width;k++){
						if(screen[k][i]){
							for(int l=j+1;l<k;l++){
								tween[l][i]=true;
							}
							break;
						}
					}
				}
			}
		}
		for(int i=0;i<height;i++){
			for(int j=0;j<width;j++){
				if(screen[j][i]){
					printf("#");
				}
				else if(tween[j][i]){
					printf("\u2022");//bullet dot
				}
				else{
					printf(" ");
				}	
			}
			printf("\n");
		}
	}
}
