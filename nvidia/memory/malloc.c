#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define SIZE        4096
#define ALIGNMENT   _Alignof(max_align_t)
#define ALIGN(size) (((size) + ALIGNMENT - 1) & ~(ALIGNMENT - 1))
#define HEADER_SIZE ALIGN(sizeof(block_t))

typedef struct block
{
    size_t        size;
    struct block* next;
} block_t;

_Alignas(max_align_t) static uint8_t buffer[SIZE];
static block_t* freelist = NULL;

void initializeMemory()
{
    freelist       = (block_t*)buffer;
    freelist->size = SIZE - HEADER_SIZE;
    freelist->next = NULL;
}

/*
 *  10 -> block size 100
 *
 *
 */

void splitBlock(block_t* block, const size_t size)
{
    size_t   offset   = HEADER_SIZE + size;
    block_t* newBlock = (block_t*)((uint8_t*)block + offset);
    newBlock->next    = block->next;
    newBlock->size    = block->size - offset;
    block->size       = size;
    block->next       = newBlock;
}

block_t* findFreeBlock(block_t** list, size_t size)
{
    block_t dummy;
    dummy.next     = *list;
    block_t* prev  = &dummy;
    block_t* block = dummy.next;
    while (block)
    {
        if (block->size >= size)
        {
            break;
        }

        prev  = block;
        block = block->next;
    }

    if (NULL == block)
    {
        /* no big enough block is found */
        return NULL;
    }

    /* split block if size is greater */
    if (HEADER_SIZE + ALIGNMENT < block->size - size)
    {
        splitBlock(block, size);
    }

    prev->next  = block->next;
    block->next = NULL;
    *list       = dummy.next;

    return block;
}

void* alloc(size_t size)
{
    if (0 == size || SIZE - HEADER_SIZE < size)
    {
        return NULL;
    }

    size = ALIGN(size);

    block_t* freeBlock = findFreeBlock(&freelist, size);
    if (NULL != freeBlock)
    {
        return (uint8_t*)freeBlock + HEADER_SIZE;
    }
    return NULL;
}

void free1(void* ptr)
{
    if (NULL == ptr)
    {
        return;
    }

    block_t* block = (block_t*)((uint8_t *)ptr - HEADER_SIZE);
    block_t  dummy;
    block_t* prev = &dummy;
    dummy.next    = freelist;
    block_t* next = dummy.next;
    while ((NULL != next) && (uint8_t*)next < (uint8_t*)block)
    {
        prev = next;
        next = next->next;
    }

    block->next = next;
    prev->next  = block;

    /* merge prev block with current block */
    if ((prev != &dummy) && (uint8_t *)prev + HEADER_SIZE + prev->size == (uint8_t *)block)
    {
        prev->size += block->size + HEADER_SIZE;
        prev->next = next;
        block = prev;
    }

    /* merge next block and current block */
    if ((next != NULL) && (uint8_t *)block + HEADER_SIZE + block->size == (uint8_t *)next)
    {
        block->size += next->size + HEADER_SIZE;
        block->next = next->next;
        next = NULL;
    }
    freelist = dummy.next;
}

static int checkFreeBlock(const char* step, const uint8_t* payload,
                          size_t expectedSize, const block_t* expectedNext)
{
    const block_t* expected = (const block_t*)(payload - HEADER_SIZE);
    const block_t* block = freelist;
    printf("%s\n", step);
    while (block != NULL && (const uint8_t*)block < (const uint8_t*)expected)
    {
        block = block->next;
    }
    if (block != expected)
    {
        printf("  FAIL: expected free block at arena offset %td\n",
               (const uint8_t*)expected - buffer);
        return 0;
    }

    int passed = block->size == expectedSize && block->next == expectedNext;
    printf("  %s: arena offset %td, payload %zu bytes (expected %zu), successor %p (expected %p)\n",
           passed ? "PASS" : "FAIL", (const uint8_t*)block - buffer,
           block->size, expectedSize, (void*)block->next, (void*)expectedNext);
    return passed;
}

int main(void)
{
    initializeMemory();

    const size_t payloadSize = ALIGN(32);
    const size_t stride = HEADER_SIZE + payloadSize;
    uint8_t* blocks[5];

    if (5 * stride + HEADER_SIZE + ALIGNMENT > SIZE)
    {
        puts("FAIL: arena is too small for the test setup");
        return 1;
    }

    printf("Arena: %zu bytes, header: %zu bytes, alignment: %zu bytes\n",
           sizeof(buffer), (size_t)HEADER_SIZE, (size_t)ALIGNMENT);
    for (size_t i = 0; i < 5; ++i)
    {
        blocks[i] = alloc(payloadSize);
        printf("alloc(%zu) -> %c at %p (expected arena offset %zu)\n",
               payloadSize, 'A' + (int)i, (void*)blocks[i], i * stride + HEADER_SIZE);
        if (blocks[i] != buffer + i * stride + HEADER_SIZE)
        {
            puts("FAIL: expected consecutive allocated blocks");
            return 1;
        }
    }

    block_t* tail = freelist;
    free1(blocks[0]);
    free1(blocks[1]);
    if (!checkFreeBlock("Free A, then B (merge left)", blocks[0],
                        2 * payloadSize + HEADER_SIZE, tail))
    {
        return 1;
    }

    free1(blocks[3]);
    free1(blocks[2]);
    const size_t mergedSize = 4 * payloadSize + 3 * HEADER_SIZE;
    if (!checkFreeBlock("Free D, then C (merge both sides)", blocks[0], mergedSize, tail))
    {
        return 1;
    }

    uint8_t* reused = alloc(mergedSize);
    printf("alloc(%zu) -> %p (expected %p)\n", mergedSize, (void*)reused, (void*)blocks[0]);
    if (reused != blocks[0] || freelist != tail)
    {
        puts("FAIL: expected allocation to reuse the merged block");
        return 1;
    }

    free1(blocks[4]);
    if (!checkFreeBlock("Free E (merge right)", blocks[4],
                        SIZE - 4 * stride - HEADER_SIZE, NULL))
    {
        return 1;
    }

    free1(reused);
    if (!checkFreeBlock("Free the reused block (restore the arena)", reused,
                        SIZE - HEADER_SIZE, NULL) || freelist != (block_t*)buffer)
    {
        return 1;
    }

    puts("All coalescing checks passed.");
    return 0;
}
