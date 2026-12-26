#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include SOURCE
int main(int argc, char **argv){
    uint16_t a[4098],b[4098];
    float (*fn[])(const void*,const void*,int)={float16_distance_l1_avx2,float16_distance_l2_avx2,float16_distance_l2_squared_avx2,bfloat16_distance_l1_avx2,bfloat16_distance_l2_avx2,bfloat16_distance_l2_squared_avx2};
    for (int i=0;i<4098;i++) {a[i]=0x3000+rand()%256;b[i]=0x3000+rand()%256;}
    if(argc==1){
        const uint16_t edge[]={0,0x8000,1,65535,0x7c00,0xfc00,0x7f80,0xff80,0x7e00,0x7fc0,0x3c00};
        for(int n=1;n<=33;n++)for(int k=0;k<n;k++)for(int x=0;x<11;x++)for(int y=0;y<11;y++){
            uint16_t ax=a[k+1],by=b[k+1];a[k+1]=edge[x];b[k+1]=edge[y];
            for(int t=0;t<6;t++){float q=fn[t](a+1,b+1,n);fwrite(&q,4,1,stdout);}
            a[k+1]=ax;b[k+1]=by;
        }
        return 0;
    }
    int n=atoi(argv[1]);
    for(int t=0;t<6;t++){
        double sum=0; clock_t st=clock();
        for(int j=0;j<8000000/n;j++){asm volatile("":::"memory");sum+=fn[t](a+1,b+1,n);}
        printf("%.6f %a\n",(clock()-st)*1e3/CLOCKS_PER_SEC,sum);
    }
}
