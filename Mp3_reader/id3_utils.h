#ifndef ID3_UTILS_H
#define ID3_UTILS_H

/**
 * @brief Structure to hold ID3 tag data.
 */
 #define MAX_TAG_SIZE 256

typedef struct {
    char title[MAX_TAG_SIZE];
    char artist[MAX_TAG_SIZE];
    char album[MAX_TAG_SIZE];
    char year[MAX_TAG_SIZE];
    char comment[MAX_TAG_SIZE];
    char genre[MAX_TAG_SIZE];
    
} TagData;

/**
 * @brief Creates a new TagData structure.
 * 
 * @return Pointer to the newly created TagData structure.
 */
TagData* create_tag_data(void);
void display_error(const char *message);
/**
TODO: Add documention as sample given above
 */
void free_tag_data(TagData *data);

#endif // ID3_UTILS_H