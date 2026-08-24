/*
 * ============================================================
 *            MP3 TAG READER & EDITOR – ID3 METADATA HANDLING
 * ============================================================
 *
 * This project implements a command-line based MP3 Tag Reader
 * and Editor that works with ID3 metadata present in MP3 files.
 *
 * The application allows users to view and modify common MP3
 * tags such as Title, Artist, Album, Year, Comment, and Genre
 * using structured command-line options.
 *
 * The project operates in two modes:
 *   ➤ View Mode (-v): Displays all available MP3 tag information
 *   ➤ Edit Mode (-e): Modifies a selected tag with new data
 *
 * ----------------------- VIEW FLOW --------------------------
 * ✔ Validates command-line arguments
 * ✔ Verifies MP3 file format (.mp3)
 * ✔ Reads ID3 tag frames from the file
 * ✔ Extracts and stores tag data in structures
 * ✔ Displays tag information in a formatted table
 *
 * ----------------------- EDIT FLOW --------------------------
 * ✔ Validates MP3 file and edit arguments
 * ✔ Reads existing ID3 metadata
 * ✔ Identifies the requested tag using tag flags
 * ✔ Updates the selected tag with new user-provided data
 * ✔ Writes modified metadata back to the MP3 file
 *
 * -------------------- PROJECT FEATURES ---------------------
 * ✔ Structured and modular design
 * ✔ Clear error handling with formatted messages
 * ✔ Safe file operations using binary mode
 * ✔ User-friendly terminal output using Unicode boxes
 *
 * -------------------- FILE STRUCTURE -----------------------
 * MP_main.c     → Main program control flow
 * view.c        → MP3 tag reading logic
 * edit.c        → MP3 tag editing logic
 * MP_main.h     → Structure definitions & function prototypes
 *
 * ------------------------- USAGE ----------------------------
 * View Tags : ./a.out -v <file.mp3>
 * Edit Tag  : ./a.out -e <file.mp3> <tag-flag> <new-data>
 *
 * ------------------------------------------------------------
 * LANGUAGE : C
 * AUTHOR   : Pranav Pawar
 * DATE     : 08-02-2026
 * ------------------------------------------------------------
 */

#include <stdio.h>
#include <string.h>
#include "MP_main.h"

View datas[6];

int main(int argc, char *argv[])
{
    /* BASIC ARGUMENT CHECK */
    if(strcmp(argv[1] , "--help") == 0)
    {
        help_display();
        return 0;
    }
    if (argc < 2)
    {
        printf(
        "╔══════════════════════════════════════════════╗\n"
        "║              ❌ ERROR                        ║\n"
        "╠══════════════════════════════════════════════╣\n"
        "║ Invalid number of arguments                  ║\n"
        "║                                              ║\n"
        "║ Usage:                                       ║\n"
        "║   %s -v <file.mp3>                           ║\n"
        "║   %s -e <file.mp3> <tag-flag> <new-data>     ║\n"
        "╚══════════════════════════════════════════════╝\n",
        argv[0], argv[0]);
        return 1;
    }

    /* VIEW OPTION */
    if (strcmp(argv[1], "-v") == 0)
    {
        if (argc < 3)
        {
            printf(
            "╔══════════════════════════════════════╗\n"
            "║              ❌ ERROR                ║\n"
            "╠══════════════════════════════════════╣\n"
            "║ Missing MP3 file                     ║\n"
            "║ Usage: %s -v <file.mp3>              ║\n"
            "╚══════════════════════════════════════╝\n",
            argv[0]);
            return 1;
        }

        char *ext = strrchr(argv[2], '.');
        if (!ext || strcmp(ext, ".mp3") != 0)
        {
            printf(
            "╔══════════════════════════════════════╗\n"
            "║              ❌ ERROR                ║\n"
            "╠══════════════════════════════════════╣\n"
            "║ Invalid file type                    ║\n"
            "║ Please provide a .mp3 file           ║\n"
            "╚══════════════════════════════════════╝\n");
            return 1;
        }

        view_tags(datas, argv);

        printf(
        "╔═════════════════════════════════════════════════╗\n"
        "║              🎵 MP3 TAG DETAILS                 ║\n"
        "╠═════════════════════════════════════════════════╣\n");

        for (int i = 0; i < 6; i++)
        {
            printf("║ %-10s : %-34s ║\n",
                   tag_name(datas[i].tag), datas[i].buffer);
        }

        printf(
        "╚═════════════════════════════════════════════════╝\n");
    }

    /* EDIT OPTION */
    else if (strcmp(argv[1], "-e") == 0)
    {
        if (argc < 5)
        {
            printf(
            "╔══════════════════════════════════════════════╗\n"
            "║              ❌ ERROR                        ║\n"
            "╠══════════════════════════════════════════════╣\n"
            "║ Insufficient arguments                       ║\n"
            "║ Usage:  -e <file.mp3> <tag> <new-data>       ║\n"
            "╚══════════════════════════════════════════════╝\n"
            );
            return 1;
        }

        char *ext = strrchr(argv[2], '.');
        if (!ext || strcmp(ext, ".mp3") != 0)
        {
            printf(
            "╔══════════════════════════════════════╗\n"
            "║               ERROR                  ║\n"
            "╠══════════════════════════════════════╣\n"
            "║ Invalid MP3 file                     ║\n"
            "╚══════════════════════════════════════╝\n");
            return 1;
        }

        /* Read existing tags */
        view_tags(datas, argv);

        /* Edit selected tag */
        Edit_by(datas, argv);

        printf(
        "╔══════════════════════════════════════╗\n"
        "║               SUCCESS                ║\n"
        "╠══════════════════════════════════════╣\n"
        "║ Tag updated successfully             ║\n"
        "╚══════════════════════════════════════╝\n");
    }

    /* INVALID OPTION */
    else
    {
        printf(
        "╔══════════════════════════════════════╗\n"
        "║               ERROR                  ║\n"
        "╠══════════════════════════════════════╣\n"
        "║ Invalid option                       ║\n"
        "║ Use --Help for usage information     ║\n"
        "╚══════════════════════════════════════╝\n");
        return 1;
    }

    return 0;
}
