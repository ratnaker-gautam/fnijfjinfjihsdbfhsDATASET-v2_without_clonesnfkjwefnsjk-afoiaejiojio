//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: interoperable
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

struct mmio_range {
	const char *name;
	uint64_t base;
	uint64_t size;
};

static const struct mmio_range mmio_ranges[] = {
	{ "ahb2apb_bridge", 0x40000000, 0x10000 },
	{ "apb_bridge", 0x40001000, 0x1000 },
	{ "uart_0", 0x40002000, 0x1000 },
	{ "uart_1", 0x40003000, 0x1000 },
	{ "i2c_0", 0x40004000, 0x1000 },
	{ "i2c_1", 0x40005000, 0x1000 },
	{ "spi_0", 0x40006000, 0x1000 },
	{ "spi_1", 0x40007000, 0x1000 },
	{ "pwm_0", 0x40008000, 0x1000 },
	{ "pwm_1", 0x40009000, 0x1000 },
};

static uint32_t mmio_read32(uint64_t addr)
{
	uint32_t *ptr = (uint32_t *)addr;
	return *ptr;
}

static void mmio_write32(uint64_t addr, uint32_t val)
{
	uint32_t *ptr = (uint32_t *)addr;
	*ptr = val;
}

static void early_init(void)
{
	// Disable all MMIO ranges
	for (size_t i = 0; i < sizeof(mmio_ranges) / sizeof(mmio_ranges[0]); i++)
		mmio_write32(mmio_ranges[i].base + 0x00, 0);

	// Enable only the MMIO ranges we need for early initialization
	mmio_write32(mmio_ranges[0].base + 0x00, 1);
	mmio_write32(mmio_ranges[1].base + 0x00, 1);
	mmio_write32(mmio_ranges[2].base + 0x00, 1);
}

int main(void)
{
	early_init();

	// Initialize the hardware and software as needed

	return 0;
}