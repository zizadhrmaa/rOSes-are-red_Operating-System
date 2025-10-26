#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "header/stdlib/string.h"
#include "header/filesystem/ext2.h"

const uint8_t fs_signature[BLOCK_SIZE] = {
    'C',
    'o',
    'u',
    'r',
    's',
    'e',
    ' ',
    ' ',
    ' ',
    ' ',
    ' ',
    ' ',
    ' ',
    ' ',
    ' ',
    ' ',
    'D',
    'e',
    's',
    'i',
    'g',
    'n',
    'e',
    'd',
    ' ',
    'b',
    'y',
    ' ',
    ' ',
    ' ',
    ' ',
    ' ',
    'L',
    'a',
    'b',
    ' ',
    'S',
    'i',
    's',
    't',
    'e',
    'r',
    ' ',
    'I',
    'T',
    'B',
    ' ',
    ' ',
    'M',
    'a',
    'd',
    'e',
    ' ',
    'w',
    'i',
    't',
    'h',
    ' ',
    '<',
    '3',
    ' ',
    ' ',
    ' ',
    ' ',
    '-',
    '-',
    '-',
    '-',
    '-',
    '-',
    '-',
    '-',
    '-',
    '-',
    '-',
    '2',
    '0',
    '2',
    '5',
    '\n',
    [BLOCK_SIZE - 2] = 'O',
    [BLOCK_SIZE - 1] = 'k',
};

char *get_entry_name(void *entry)
{
    return (char *)((struct EXT2DirectoryEntry *)entry + 1);
};

uint16_t get_entry_record_len(uint8_t name_len) {
};

uint32_t get_dir_first_child_offset(void *ptr) {
};

uint32_t inode_to_bgd(uint32_t inode) {
};

uint32_t inode_to_local(uint32_t inode) {
};

void init_directory_table(struct EXT2Inode *node, uint32_t inode, uint32_t parent_inode) {
};

bool is_empty_storage(void) {
};

void create_ext2(void) {
};

void initialize_filesystem_ext2(void) {
};

bool is_directory_empty(uint32_t inode) {
};

int8_t read_directory(struct EXT2DriverRequest *prequest) {
};

int8_t read(struct EXT2DriverRequest request) {
};

int8_t write(struct EXT2DriverRequest *request) {
};

int8_t delete(struct EXT2DriverRequest request) {
};

uint32_t allocate_node(void) {
};

void deallocate_node(uint32_t inode) {
};

void deallocate_blocks(void *loc, uint32_t blocks) {
};

uint32_t deallocate_block(uint32_t *locations, uint32_t blocks, struct BlockBuffer *bitmap, uint32_t depth, uint32_t *last_bgd, bool bgd_loaded) {
};

void allocate_node_blocks(void *ptr, struct EXT2Inode *node, uint32_t prefered_bgd) {
};

void sync_node(struct EXT2Inode *node, uint32_t inode) {
};