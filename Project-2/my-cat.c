/* LUT Project 2; specification: https://github.com/remzi-arpacidusseau/ostep-projects */
/* Implementation drafted with ChatGPT; review and validate before submission. */
#include <stdio.h>
int main(int argc,char **argv) {
    /* Copy bytes without adding newlines. */
    for(int i=1;i<argc;i++) {
        FILE *f=fopen(argv[i],"rb"); if(!f){puts("my-cat: cannot open file");return 1;}
        unsigned char buf[8192]; size_t n;
        while((n=fread(buf,1,sizeof buf,f))>0) if(fwrite(buf,1,n,stdout)!=n){fclose(f);return 1;}
        int bad=ferror(f); fclose(f); if(bad)return 1;
    }
    return 0;
}
