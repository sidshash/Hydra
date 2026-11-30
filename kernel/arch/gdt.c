#include <stdint.h>
#include <arch/gdt.h>
#include <scheduling/tss.h>
#include <kernel/tty.h>
#define KERNEL_CODE_ACCESS_TYPE (0x9A) // 1001 1010b: P=1, DPL=0, S=1, E=1, RW=1
#define KERNEL_DATA_ACCESS_TYPE (0x92) // 1001 0010b: P=1, DPL=0, S=1, E=0, RW=1 (Writable!)
#define USER_CODE_ACCESS_TYPE   (0xFA) // 1111 1010b: P=1, DPL=3, S=1, E=1, RW=1
#define USER_DATA_ACCESS_TYPE   (0xF2) // 1111 0010b: P=1, DPL=3, S=1, E=0, RW=1 (Writable!)
#define TSS_ACCESS_TYPE         (0x89) // 1000 1001b: 64-bit TSS (Available)



static GDT gdt;


static SEGMENT_DESCRIPTOR_8B create_segment_descriptor8B(uint32_t base, uint8_t type, uint8_t segment){
  return (SEGMENT_DESCRIPTOR_8B){
    .limit = 0xFFFF,
    .base_low = base,
    .base = base >> 16,
    .type = type,
    .segment = segment,
    .base_high = base >> 24
  };
}
//base, type
static SEGMENT_DESCRIPTOR_16B create_segment_descriptor16B(uint64_t base, uint8_t type){
  return (SEGMENT_DESCRIPTOR_16B){
    .limit = 0xFFFF,
    .base_low = base,
    .base = base >> 16,
    .type = type,
    .segment = 0,
    .base_high = base >> 24,
    .base_higher = base >> 32,
    .reserved = 0x0ULL
  };
}

typedef struct {
  uint16_t size;
  uint64_t address;
} __attribute__((packed)) GDTR;

extern void load_gdt(const GDTR *ptr);


void gdt_init(){
  uint64_t tss = get_tss();
  gdt.null = create_segment_descriptor8B(0, 0, 0);
  gdt.kernel_code = create_segment_descriptor8B(0, KERNEL_CODE_ACCESS_TYPE, 0xAF);
  gdt.kernel_data = create_segment_descriptor8B(0, KERNEL_DATA_ACCESS_TYPE, 0x8F);
  gdt.user_code   = create_segment_descriptor8B(0, USER_CODE_ACCESS_TYPE, 0xAF);
  gdt.user_data   = create_segment_descriptor8B(0, USER_DATA_ACCESS_TYPE, 0x8F);
  gdt.tss         = create_segment_descriptor16B(tss, TSS_ACCESS_TYPE);

  GDTR gdtr;
  gdtr.size = sizeof(gdt) - 1;
  gdtr.address = (uint64_t)&gdt;

  k_puts("GDT initialised\n");

  load_gdt(&gdtr);
  k_puts("GDT Loaded\n");
}
