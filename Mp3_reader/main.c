/**
 * @file main.c
 * @brief Main entry point for the MP3 Tag Reader application.
 */

 #include <stdio.h>
 #include <string.h>
 #include "id3_reader.h"
 #include "id3_writer.h"
 
 /**
  * @brief Displays the help message for the MP3 Tag Reader application.
  */
 void display_help() {
     printf("Usage: mp3tagreader [options] filename\n");
     printf("Options:\n");
     printf("  --help                 Display help\n");
     printf("  -v filename            View tags\n");
     printf("  -e tag value filename  Edit tags\n");
     printf("\nTags:\n");
     printf("  -t  Title\n");
     printf("  -a  Artist\n");
     printf("  -A  Album\n");
     printf("  -y  Year\n");
     printf("  -c  Comment\n");
     printf("  -g  Genre\n");
 }
 
 /**
  * @brief Checks if the given filename has an .mp3 extension.
  * 
  * @param filename The filename to check.
  * @return 1 if valid, 0 otherwise.
  */
 int is_valid_mp3_file(const char *filename) {
     const char *ext = strrchr(filename, '.');  // Find last occurrence of '.'
     if (!ext || strcmp(ext, ".mp3") != 0) {
         return 0;  // Invalid file extension
     }
     return 1;  // Valid MP3 file
 }
 
 /**
  * @brief Main function to handle command-line arguments.
  */
 int main(int argc, char *argv[]) {
     if (argc < 2) {
         display_help();
         return 1;
     }
 
     if (strcmp(argv[1], "--help") == 0) {
         display_help();
         return 0;
     } 
     else if (strcmp(argv[1], "-v") == 0) {
         if (argc != 3) {
             display_error("Usage: ./mp3tagreader -v filename");
             return 1;
         }
         if (!is_valid_mp3_file(argv[2])) {
             display_error("Invalid file type. Please provide  .mp3 file.");
             return 1;
         }
         view_tags(argv[2]);
     } 
     else if (strcmp(argv[1], "-e") == 0) {
         if (argc != 5) {
             display_error("Usage: ./mp3tagreader -e (-t/-a/-A/-y/-c/-g) \"new value\" filename");
             return 1;
         }
         if (!is_valid_mp3_file(argv[4])) {
             display_error("Invalid file type. Please provide  .mp3 file.");
             return 1;
         }
         if (edit_tag(argv[4], argv[2], argv[3]) != 0) {
             display_error("Failed to edit tag.");
             return 1;
         }
         printf("Tag edited successfully.\n");
     } 
     else {
         display_error("Invalid option. Use --help for usage information.");
         return 1;
     }
 
     return 0;
 }
 