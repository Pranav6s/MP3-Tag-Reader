#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"MP_main.h"

int Edit_by(View *datalist, char *argv[])
{
    int index = -1;
    const char *op = argv[3];

    /* TITLE */
    if(strcmp(op, "-t") == 0)
    {
        for(int i = 0; i < 6; i++)
        {
            if(strcmp("TIT2", datalist[i].tag) == 0)
            {
                index = i;
                break;
            }
        }
    }

    /* ARTIST */
    else if(strcmp(op, "-A") == 0)
    {
        for(int i = 0; i < 6; i++)
        {
            if(strcmp("TPE1", datalist[i].tag) == 0)
            {
                index = i;
                break;
            }
        }
    }

    /* ALBUM */
    else if(strcmp(op, "-a") == 0)
    {
        for(int i = 0; i < 6; i++)
        {
            if(strcmp("TALB", datalist[i].tag) == 0)
            {
                index = i;
                break;
            }
        }
    }

    /* YEAR */
    else if(strcmp(op, "-y") == 0)
    {
        for(int i = 0; i < 6; i++)
        {
            if(strcmp("TYER", datalist[i].tag) == 0)
            {
                index = i;
                break;
            }
        }
    }

    /* GENRE */
    else if(strcmp(op, "-m") == 0)
    {
        for(int i = 0; i < 6; i++)
        {
            if(strcmp("TCON", datalist[i].tag) == 0)
            {
                index = i;
                break;
            }
        }
    }

    /* COMMENT */
    else if(strcmp(op, "-c") == 0)
    {
        for(int i = 0; i < 6; i++)
        {
            if(strcmp("COMM", datalist[i].tag) == 0)
            {
                index = i;
                break;
            }
        }
    }

    /* INVALID OPTION */
    else
    {
        printf(
        "╔══════════════════════════════════════╗\n"
        "║              ❌ ERROR                ║\n"
        "╠══════════════════════════════════════╣\n"
        "║ Invalid tag option provided          ║\n"
        "║ Option : %-28s ║\n"
        "╚══════════════════════════════════════╝\n",
        op);
        return 1;
    }

    /* TAG FOUND CHECK */
    if(index == -1)
    {
        printf(
        "╔══════════════════════════════════════╗\n"
        "║              ⚠️ WARNING              ║\n"
        "╠══════════════════════════════════════╣\n"
        "║ Requested tag not found in MP3       ║\n"
        "║ Option : %-28s ║\n"
        "╚══════════════════════════════════════╝\n",
        op);
        return 1;
    }

    /* EDIT CONTENT */
    Edit_content(index, datalist, argv);

    return 0;
}
