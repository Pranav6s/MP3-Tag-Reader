#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"MP_main.h"

int Edit_content(int index, View *datalist, char *argv[])
{
    FILE *fptr;
    FILE *fptr2;

    fptr = fopen(argv[2], "rb");
    if (fptr == NULL)
    {
        printf(
        "╔══════════════════════════════════════╗\n"
        "║              Error !!                ║\n"
        "╠══════════════════════════════════════╣\n"
        "║ Failed to open input MP3 file        ║\n"
        "║ File : %-28s ║\n"
        "╚══════════════════════════════════════╝\n",
        argv[2]);
        return 1;
    }

    int len = strlen(argv[4]);
    long len2 = datalist[index].ptrpos;

    fptr2 = fopen("temp.mp3", "wb");
    if (fptr2 == NULL)
    {
        printf(
        "╔══════════════════════════════════════╗\n"
        "║                ERROR                 ║\n"
        "╠══════════════════════════════════════╣\n"
        "║ Failed to create temporary file      ║\n"
        "╚══════════════════════════════════════╝\n");
        fclose(fptr);
        return 1;
    }

    rewind(fptr);

    char buffer[1024];
    size_t bytes;

    /* Copy data till tag position */
    while ((bytes = fread(buffer, 1, sizeof(char), fptr)) > 0)
    {
        if (ftell(fptr) > len2)
            break;

        fwrite(buffer, 1, bytes, fptr2);
    }

    /* Convert length to big endian */
    int n = len;
    len = len + 1;
    unsigned char *cptr = (unsigned char *)&len;

    char temp = cptr[3];
    cptr[3] = cptr[0];
    cptr[0] = temp;

    temp = cptr[2];
    cptr[2] = cptr[1];
    cptr[1] = temp;

    fwrite(&len, sizeof(int), 1, fptr2);

    /* Skip flags */
    fseek(fptr, 3, SEEK_CUR);
    for (int i = 0; i < 3; i++)
    {
        bytes = fread(buffer, 1, 1, fptr);
        fwrite(buffer, 1, bytes, fptr2);
    }

    /* Write new tag data */
    fwrite(argv[4], 1, n, fptr2);

    /* Skip old tag data */
    fseek(fptr, datalist[index].size - 1, SEEK_CUR);

    /* Copy remaining file */
    while ((bytes = fread(buffer, 1, sizeof(buffer), fptr)) > 0)
    {
        fwrite(buffer, 1, bytes, fptr2);
    }

    fclose(fptr);
    fclose(fptr2);

    remove(argv[2]);
    rename("temp.mp3", argv[2]);

    printf(
    "╔══════════════════════════════════════╗\n"
    "║               SUCCESS                ║\n"
    "╠══════════════════════════════════════╣\n"
    "║ MP3 tag updated successfully         ║\n"
    "║ File : %-28s  ║\n"
    "╚══════════════════════════════════════╝\n",
    argv[2]);

    return 0;
}
