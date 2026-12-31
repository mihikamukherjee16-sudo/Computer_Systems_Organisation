#define ADD 0
#define SUB 1
#define AND 2
#define SLT 3
#define SLL 4
#define SRA 5
#define ADDI 6
#define ANDI 7
#define LD 8
#define LW 9
#define LB 10
#define SD 11
#define SW 12
#define SB 13
#define LUI 14
#define BEQ 15
#define ORI 16
#define XORI 17
#include "hash_table.h"

/*
 * This hash table is used to simulate memory.
 * It will map addresses to data in memory.
 * Each address maps to a single byte (8 bits, a uint8_t).
 */
extern hashtable *data;

extern uint64_t registers[32];

/*
 * The "info" struct holds the information that stages
 * pass between each other, with the exception of fetch
 * passing the instruction to decode. info's fields will
 * correspond to different values used in the execution of
 * instructions. Not all values will be used in every instruction,
 * in fact no instruction uses all of them. Fields
 * not needed for the execution of an instruction
 * can be left empty (or 0). Additionally, the info
 * struct will be used in different ways for each of
 * the stage -> stage communication steps.
 */
typedef struct {
    uint32_t inst; // Instruction type
    uint64_t rd; // Destination register
    uint64_t rs1; // Source register 1
    uint64_t rs2; // Source register 2
    uint64_t imm; // Immediate value
    uint64_t res; // Result
} info_t;

/*
 * Returns the current instruction according to the
 * program counter (PC).
 */
uint32_t fetch(uint64_t PC, uint32_t *instructions);

/*
 * Returns the results of the decode stage.
 * The info struct returned by decode is passed as
 * the input to execute.
 */
info_t decode(uint32_t inst);

/*
 * Returns the results of the execute stage.
 * The info struct returned by execute is passed as
 * the input to memory.
 */
info_t execute(info_t info);

/*
 * Updates the memory hash table appropriately.
 * Returns the results of the memory stage.
 * The info struct returned by memory is passed as
 * the input to writeback.
 */
info_t memory(info_t info);

/*
 * Updates the registers appropriately.
 * Returns the program counter (PC) of the next
 * instruction.
 */
uint64_t writeback(uint64_t PC, info_t info);
