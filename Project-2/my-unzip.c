/* LUT Project 2; specification: https://github.com/remzi-arpacidusseau/ostep-projects */
/* Implementation drafted with ChatGPT; review and validate before submission. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
int main(int argc,char **argv){
    if(argc<2){puts("my-unzip: file1 [file2 ...]");return 1;}
    for(int i=1;i<argc;i++){
        FILE *f=fopen(argv[i],"rb");if(!f){fprintf(stderr,"my-unzip: cannot open file\n");return 1;}
        unsigned char record[5],buf[8192];size_t n;
        /* Decode each five-byte record; reject incomplete or invalid runs. */
        while((n=fread(record,1,5,f))>0){int32_t count;if(n!=5){fclose(f);return 1;}memcpy(&count,record,4);if(count<=0){fclose(f);return 1;}memset(buf,record[4],sizeof buf);while(count>0){size_t k=(size_t)count<sizeof buf?(size_t)count:sizeof buf;if(fwrite(buf,1,k,stdout)!=k){fclose(f);return 1;}count-=(int32_t)k;}}
        int bad=ferror(f);fclose(f);if(bad)return 1;
    }
    return fflush(stdout)==EOF;
}
