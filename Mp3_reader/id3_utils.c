
#include<stdio.h>
#include <stdlib.h>
#include <string.h>
#include "id3_utils.h"

/**
TODO: Add documention 
 */
TagData* create_tag_data() 
{
    TagData *data = (TagData *)malloc(sizeof(TagData));
    if (data) 
    {
        memset(data, 0, sizeof(TagData));
        
        // Set default values
        strncpy(data->title, "Unknown", MAX_TAG_SIZE - 1);
        strncpy(data->artist, "Unknown", MAX_TAG_SIZE - 1);
        strncpy(data->album, "Unknown", MAX_TAG_SIZE - 1);
        strncpy(data->year, "Unknown", MAX_TAG_SIZE - 1);
        strncpy(data->comment, "Unknown", MAX_TAG_SIZE - 1);
        strncpy(data->genre, "Unknown", MAX_TAG_SIZE - 1);
        
        // Ensure null termination
        data->title[MAX_TAG_SIZE - 1] = '\0';
        data->artist[MAX_TAG_SIZE - 1] = '\0';
        data->album[MAX_TAG_SIZE - 1] = '\0';
        data->year[MAX_TAG_SIZE - 1] = '\0';
        data->comment[MAX_TAG_SIZE - 1] = '\0';
        data->genre[MAX_TAG_SIZE - 1] = '\0';
        // Initialize other fields as needed
    }
    return data;
}

/**
TODO: Add documention as sample given
 */
void free_tag_data(TagData *data) 
{
    if (data) 
    {
        free(data);
    }
}
void display_error(const char *message) 
{
    fprintf(stderr, "Error: %s\n", message);
}
