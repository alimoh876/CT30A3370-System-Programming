/* LUT Project 2; specification: https://github.com/remzi-arpacidusseau/ostep-projects */
/* Implementation drafted with ChatGPT; review and validate before submission. */
#include <stdio.h>
#include <stdint.h>
#include <limits.h>
static int emit(int32_t n,int c){unsigned char b=(unsigned char)c;return fwrite(&n,4,1,stdout)==1 && fwrite(&b,1,1,stdout)==1;}
int main(int argc,char **argv){
    if(argc<2){puts("my-zip: file1 [file2 ...]");return 1;}
    int last=0,c;int32_t count=0;
    /* Preserve a run across input-file boundaries. */
    for(int i=1;i<argc;i++){
        FILE *f=fopen(argv[i],"rb");if(!f){fprintf(stderr,"my-zip: cannot open file\n");return 1;}
        while((c=fgetc(f))!=EOF){if(count && (c!=last || count==INT32_MAX)){if(!emit(count,last)){fclose(f);return 1;}count=0;}last=c;count++;}
        int bad=ferror(f);fclose(f);if(bad)return 1;
    }
    if(count && !emit(count,last))return 1;
    return fflush(stdout)==EOF;
}
