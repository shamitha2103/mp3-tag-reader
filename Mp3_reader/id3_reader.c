/**
 * @file id3_reader.c
 * @brief Implementation of functions for reading ID3 tags from MP3 files.
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include "id3_reader.h"
 
 // Forward declaration of helper function
 static const char* get_genre_string(unsigned char genre);
 static unsigned long get_syncsafe_integer(const unsigned char bytes[4]);
 
 /**
 TODO: Add documention as sample given
  */
 TagData* read_id3_tags(const char *filename) 
 {
     FILE *fp = fopen(filename, "rb");
     if (!fp) {
         display_error("Cannot open file");
         return NULL;
     }
 
     TagData *data = create_tag_data();
     if (!data) {
         fclose(fp);
         display_error("Memory allocation failed");
         return NULL;
     }
 
     // Read ID3v2 header
     unsigned char header[10];
     if (fread(header, 1, 10, fp) != 10) 
     {
        free_tag_data(data);
        fclose(fp);
        display_error("Failed to read ID3v2 header");
        return NULL;
     }
 
     // Check for ID3v2.3 tag
     if (memcmp(header, "ID3", 3) != 0 || header[3] != 3) {
         free_tag_data(data);
         fclose(fp);
         display_error("No ID3v2.3 tag found");
         return NULL;
     }
 
     // Get tag size (excluding header)
     unsigned long tag_size = get_syncsafe_integer(header + 6);
 
     // Read frames until we reach the end of the tag
     unsigned long bytes_read = 0;
     while (bytes_read < tag_size) {
         // Read frame header
         unsigned char frame_header[10];
         if (fread(frame_header, 1, 10, fp) != 10) break;
 
         // Check if we've reached padding
         if (frame_header[0] == 0) break;
 
         // Get frame ID and size
         char frame_id[5] = {0};
         memcpy(frame_id, frame_header, 4);
         
         unsigned long frame_size = 
             (frame_header[4] << 24) |
             (frame_header[5] << 16) |
             (frame_header[6] << 8) |
             frame_header[7];
 
         // Skip flags
         unsigned char flags[2];
         memcpy(flags, frame_header + 8, 2);
 
         // Allocate buffer for frame content
         char *content = malloc(frame_size + 1);
         if (!content) break;
 
         // Read frame content
         if (fread(content, 1, frame_size, fp) != frame_size) {
             free(content);
             break;
         }
         content[frame_size] = '\0';
 
         // Skip first byte (text encoding) for text frames
         char *text = content + 1;
         
         // Store frame content based on frame ID
         if (strcmp(frame_id, "TIT2") == 0) {
             strncpy(data->title, text, MAX_TAG_SIZE - 1);
         }
         else if (strcmp(frame_id, "TPE1") == 0) {
             strncpy(data->artist, text, MAX_TAG_SIZE - 1);
         }
         else if (strcmp(frame_id, "TALB") == 0) {
             strncpy(data->album, text, MAX_TAG_SIZE - 1);
         }
         else if (strcmp(frame_id, "TYER") == 0) {
             strncpy(data->year, text, MAX_TAG_SIZE - 1);
         }
         else if (strcmp(frame_id, "COMM") == 0) {
             // Skip language and description for comment
             char *comment = strchr(text + 3, '\0') + 1;
             if (comment) {
                 strncpy(data->comment, comment, MAX_TAG_SIZE - 1);
             }
         }
         else if (strcmp(frame_id, "TCON") == 0) {
             strncpy(data->genre, text, MAX_TAG_SIZE - 1);
         }
 
         free(content);
         bytes_read += 10 + frame_size;  // Frame header (10 bytes) + content
     }
 
     fclose(fp);
     return data;
 }
 
 // Helper function implementation
 static const char* get_genre_string(unsigned char genre) {
     static char genre_str[4];
     snprintf(genre_str, sizeof(genre_str), "%d", genre);
     return genre_str;
 }
 
 static unsigned long get_syncsafe_integer(const unsigned char bytes[4]) {
     return ((bytes[0] & 0x7F) << 21) |
            ((bytes[1] & 0x7F) << 14) |
            ((bytes[2] & 0x7F) << 7) |
            (bytes[3] & 0x7F);
 }
 
 /**
 TODO: Add documention as sample given
  */
 void display_metadata(const TagData *data) 
 {
     // Implementation for displaying metadata
     
 }
 
 /**
 TODO: Add documention as sample given
  */
 void view_tags(const char *filename) 
 {
     TagData *data = read_id3_tags(filename);
     if (!data) {
         return;  // Error already displayed
     }
 
     printf("\n");
     printf("-------------------------------------------------------------\n");
     printf("             🎵 MP3 tag Reader & Editor 🎵                  \n");
     printf("-------------------------------------------------------------\n");
     printf("  File    : %-34s ║\n", filename);
     printf("  Version : ID3v2.3                                          \n");
     printf("-------------------------------------------------------------\n");
     printf("  🎼 Title   : %-30s  \n", data->title);
     printf("  🎤 Artist  : %-30s  \n", data->artist);
     printf("  💽 Album   : %-30s  \n", data->album);
     printf("  📅 Year    : %-30s  \n", data->year);
     printf("  💬 Comment : %-30s  \n", (data->comment[0] != '\0') ? data->comment : "N/A");
     printf("  🎶 Genre   : %-30s  \n", data->genre);
     printf("-------------------------------------------------------------\n");
     free_tag_data(data);
 }
 