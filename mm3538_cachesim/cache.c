#include <math.h>
#include <stdbool.h>
#include <stdio.h>

#include "memcheck.h"
#include "cache.h"
#include "cache_stats.h"
#include "print_helpers.h"

cache_t *make_cache(int capacity, int block_size, int assoc) {
  cache_t *cache = my_malloc(sizeof(cache_t));
  cache->stats = make_cache_stats();

  cache->capacity = capacity;     // in Bytes
  cache->block_size = block_size; // in Bytes
  cache->assoc = assoc;           // 1, 2, 3... etc.


  // first, correctly set these 5 variables. THEY ARE ALL WRONG
  // note: you may find math.h's log2 function useful
  cache->n_cache_line = capacity/block_size;
  cache->n_set = capacity/(assoc*block_size);
  cache->n_offset_bit = log2(block_size);
  cache->n_index_bit = log2(capacity/(assoc*block_size));
  cache->n_tag_bit = ADDRESS_SIZE - log2(capacity) + log2(assoc);

  // next create the cache lines and the array of LRU bits
  // - malloc an array with n_rows
  // - for each element in the array, malloc another array with n_col
 

  cache->lines = my_malloc(cache->n_set*sizeof(cache_line_t*)); 
  for (int i = 0; i < cache->n_set; i++ ){
    cache->lines[i] = my_malloc(assoc*sizeof(cache_line_t));
  }
  cache->lru_way = my_malloc(cache->n_set*sizeof(int));

  // initializes cache tags to 0, dirty bits to false,
  // is_valid to false, and LRU bits to 0
  
  for (int i = 0; i < cache->n_set; i++) {
    for (int j = 0; j < assoc; j++) {
      cache->lines[i][j].tag = 0;
      cache->lines[i][j].dirty_f = false;
      cache->lines[i][j].is_valid = false;
      cache->lru_way[i] = 0;
    }
  }

  return cache;
}

/** Given a configured cache, deallocate all memory associated with it
 */
void free_cache(cache_t *cache) {
  for (int i = 0; i < cache->n_set; i++){
    my_free(cache->lines[i]);
  }
  my_free(cache->lines);
  my_free(cache->lru_way);
  free_cache_stats(cache->stats);
  my_free(cache);
}

/* Given a configured cache, returns the tag portion of the given address.
 *
 * Example: a cache with 4 bits each in tag, index, offset
 * in binary -- get_cache_tag(0b111101010001) returns 0b1111
 * in decimal -- get_cache_tag(3921) returns 15
 */
unsigned long get_cache_tag(cache_t *cache, unsigned long addr) {
  unsigned long cache_tag = addr >> (cache->n_index_bit + cache->n_offset_bit);
  return cache_tag;
}

/* Given a configured cache, returns the index portion of the given address.
 *
 * Example: a cache with 4 bits each in tag, index, offset
 * in binary -- get_cache_index(0b111101010001) returns 0b0101
 * in decimal -- get_cache_index(3921) returns 5
 */
unsigned long get_cache_index(cache_t *cache, unsigned long addr) {
  unsigned long index = (addr >> (cache->n_offset_bit)) & ((1 << cache-> n_index_bit)-1);
  return index;
}

/* Given a configured cache, returns the given address with the offset bits
 * zeroed out.
 *
 * Example: a cache with 4 bits each in tag, index, offset
 * in binary -- get_cache_block_addr(0b111101010001) returns 0b111101010000
 * in decimal -- get_cache_block_addr(3921) returns 3920
 */
unsigned long get_cache_block_addr(cache_t *cache, unsigned long addr) {
  unsigned long block_addr = (addr >> (cache->n_offset_bit)) << cache->n_offset_bit;
  return block_addr;
}

/* this method takes a cache, an address, and an action
 * it proceses the cache access. functionality in no particular order:
 *   - look up the address in the cache, determine if hit or miss
 *   - update the LRU_way, cacheTags, is_valid, dirty flags if necessary
 *   - update the cache statistics (call update_stats)
 * return true if there was a hit, false if there was a miss
 * Use the "get" helper functions above. They make your life easier.
 */
bool access_cache(cache_t *cache, unsigned long addr, enum action_t action) {
  unsigned long tag = get_cache_tag(cache, addr);
  unsigned long index = get_cache_index(cache, addr);
  bool hit = false;
  int way = 0;
  bool writeback = false;
  for (int j = 0; j < cache->assoc; j++){
    
     if (cache->lines[index][j].is_valid && cache->lines[index][j].tag == tag){
      hit = true;
      way = j;
      break;
     }
  }
    if (!hit){ 
      way = cache->lru_way[index];
      //valid and dirty so writeback 
      if (cache->lines[index][way].is_valid && cache->lines[index][way].dirty_f){
        writeback = true;
    }
      cache->lines[index][way].is_valid = true;
      cache->lines[index][way].tag = tag;
      cache->lines[index][way].dirty_f = false;
      }

    if (action == STORE){
      cache->lines[index][way].dirty_f = true; //regardless of hit or miss
    }
   
    cache->lru_way[index] = (way+1)%cache->assoc;
   
    update_stats(cache->stats, hit, writeback, action);

  return hit; // cache hit should return true
}
