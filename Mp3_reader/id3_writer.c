/**
 * @file id3_writer.c
 * @brief Implementation of functions for writing and editing ID3 tags in MP3 files.
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include "id3_writer.h"
 #include "id3_reader.h"
 #include "id3_utils.h"

 
 /**
  * @brief Writes the ID3 tags to an MP3 file.
  * 
  * @param filename The name of the MP3 file.
  * @param data Pointer to the TagData structure containing the ID3 tags.
  * @return 0 on success, non-zero on failure.
  */
 int write_id3_tags(const char *filename, const TagData *data) {
     FILE *fp = fopen(filename, "r+b"); // Open file for reading and writing
     if (!fp) {
         display_error("Cannot open file for writing");
         return 1;
     }
 
     unsigned char header[10];
     if (fread(header, 1, 10, fp) != 10) {
         fclose(fp);
         display_error("Failed to read ID3v2 header");
         return 1;
     }
 
     if (memcmp(header, "ID3", 3) != 0) {
         fclose(fp);
         display_error("No ID3v2.3 tag found");
         return 1;
     }
 
     fseek(fp, 10, SEEK_SET);
 
     struct {
         char id[4];
         const char *value;
         int extra_bytes; // Extra bytes for non-text frames (like COMM)
     } frames[] = {
         {"TIT2", data->title, 0},
         {"TPE1", data->artist, 0},
         {"TALB", data->album, 0},
         {"TYER", data->year, 0},
         {"COMM", data->comment, 4},  // COMMENT has extra language & descriptor bytes
         {"TCON", data->genre, 0}
     };
 
     for (int i = 0; i < 6; i++) {
         if (strlen(frames[i].value) == 0) continue;
 
         char frame_header[10] = {0};
         memcpy(frame_header, frames[i].id, 4);
         unsigned int frame_size = strlen(frames[i].value) + 1 + frames[i].extra_bytes;
 
         frame_header[4] = (frame_size >> 24) & 0xFF;
         frame_header[5] = (frame_size >> 16) & 0xFF;
         frame_header[6] = (frame_size >> 8) & 0xFF;
         frame_header[7] = frame_size & 0xFF;
 
         fwrite(frame_header, 1, 10, fp);
         fputc(0, fp);  // UTF-8 encoding
 
         if (strcmp(frames[i].id, "COMM") == 0) {
             fwrite("eng\0", 1, 4, fp);  // Standard 3-byte language + null terminator
         }
 
         fwrite(frames[i].value, 1, frame_size - 1 - frames[i].extra_bytes, fp);
     }
 
     fclose(fp);
     return 0;
 }
 
 /**
  * @brief Edits a specific ID3 tag in an MP3 file.
  *
  * @param filename The name of the MP3 file.
  * @param tag The tag to edit (e.g., "-t" for title, "-a" for artist).
  * @param value The new value for the tag.
  * @return 0 on success, non-zero on failure.
  */
 int edit_tag(const char *filename, const char *tag, const char *value) {
     printf("DEBUG: Attempting to edit file: %s\n", filename);
 
     TagData *data = read_id3_tags(filename);
     if (!data) {
         printf("ERROR: Could not read tags.\n");
         return 1; // Failed to read tags
     }
 
     printf("DEBUG: Modifying tag %s with value: %s\n", tag, value);
 
     // Determine which tag to modify
     if (strcmp(tag, "-t") == 0) {
         strncpy(data->title, value, MAX_TAG_SIZE - 1);
     } else if (strcmp(tag, "-a") == 0) {
         strncpy(data->artist, value, MAX_TAG_SIZE - 1);
     } else if (strcmp(tag, "-A") == 0) {
         strncpy(data->album, value, MAX_TAG_SIZE - 1);
     } else if (strcmp(tag, "-y") == 0) {
         strncpy(data->year, value, MAX_TAG_SIZE - 1);
     } else if (strcmp(tag, "-c") == 0) {
         strncpy(data->comment, value, MAX_TAG_SIZE - 1);
     } else if (strcmp(tag, "-g") == 0) {
         strncpy(data->genre, value, MAX_TAG_SIZE - 1);
     } else {
         printf("ERROR: Invalid tag option.\n");
         free_tag_data(data);
         return 1;
     }
 
     printf("DEBUG: Writing modified tags back to file...\n");
     int result = write_id3_tags(filename, data);
     free_tag_data(data);
 
     if (result == 0) {
         printf("SUCCESS: Tag edited successfully.\n");
     } else {
         printf("ERROR: Failed to write tags.\n");
     }
 
     return result;
 }
 