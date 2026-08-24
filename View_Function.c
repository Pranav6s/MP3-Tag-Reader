#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"MP_main.h"

int view_tags(View *datas, char *argv[])
{
    FILE *fptr;
    fptr = fopen(argv[2], "r");

    if (fptr == NULL)
    {
        printf(
        "╔══════════════════════════════════════╗\n"
        "║              ❌ ERROR                ║\n"
        "╠══════════════════════════════════════╣\n"
        "║ Unable to open MP3 file              ║\n"
        "║ File : %-28s  ║\n"
        "╚══════════════════════════════════════╝\n",
        argv[2]);
        return 1;
    }

    fseek(fptr, 10, SEEK_SET);   // ID3 header (10 bytes)

    for (int i = 0; i < 6; i++)
    {
        fread(datas[i].tag, 1, 4, fptr);
        datas[i].tag[4] = '\0';

        datas[i].ptrpos = ftell(fptr);

        fread(&datas[i].size, 4, 1, fptr);

        /* Big endian to little endian */
        unsigned char *cptr = (unsigned char *)&datas[i].size;
        unsigned char temp;

        temp = cptr[3]; cptr[3] = cptr[0]; cptr[0] = temp;
        temp = cptr[2]; cptr[2] = cptr[1]; cptr[1] = temp;

        fseek(fptr, 3, SEEK_CUR);   // skip encoding & flags

        fread(datas[i].buffer, 1, datas[i].size - 1, fptr);
        datas[i].buffer[datas[i].size - 1] = '\0';
    }

    fclose(fptr);
    return 0;
}


// change tag into name
const char *tag_name(const char *tag)
{
    if(strcmp(tag, "TIT2") == 0) 
    return "Title    ";
    if(strcmp(tag, "TPE1") == 0) 
    return "Artist   ";
    if(strcmp(tag, "TALB") == 0) 
    return "Album    ";
    if(strcmp(tag, "TYER") == 0) 
    return "Year     ";
    if(strcmp(tag, "TCON") == 0) 
    return "Composer ";
    if(strcmp(tag, "COMM") == 0) 
    return "Comment  ";
    else
    return "Unknown";
}

int help_display()
{
    printf(
    "╔══════════════════════════════════════════════╗\n"
    "║               HELP MENU                      ║\n"
    "╠══════════════════════════════════════════════╣\n"
    "║  -v  : View MP3 tag contents                 ║\n"
    "║  -e  : Edit MP3 tag contents                 ║\n"
    "║                                              ║\n"
    "║  Tag Editing Options:                        ║\n"
    "║   -t  : Edit song title                      ║\n"
    "║   -a  : Edit artist name                     ║\n"
    "║   -A  : Edit album name                      ║\n"
    "║   -y  : Edit year                            ║\n"
    "║   -m  : Edit content                         ║\n"
    "║   -c  : Edit comment                         ║\n"
    "╚══════════════════════════════════════════════╝\n"
    );

    return 0;
}


