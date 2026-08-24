#ifndef MP_MAIN_H
#define MP_MAIN_H

typedef struct
{
    char tag[5];    //4 bytes for tag and 1 for NULL
    char buffer[1024];   // data
    int size;   // size in big endian
    long ptrpos; // pointer position 
} View;

int view_tags(View *datas, char *argv[]); // view the tags and information
const char *tag_name(const char *tag); // comparing tagname 
int help_display(); // help display
int Edit_by(View *datalist, char *argv[]); // checking what are we editing and calling function Edit_contact
int Edit_content(int index, View *datalist, char *argv[]); // edit Content in selected tag

#endif
