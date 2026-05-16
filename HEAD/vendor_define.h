#ifndef _VENDOR_DEFINE_
#define _VENDOR_DEFINE_

#include "stdint.h"
#include "pd_send.h"

typedef enum{
	DISCOVER_IDENTITY_CMD = 1,
	DISCOVER_SVIDS_CMD,
	DISCOVER_MODES_CMD,
	ENTER_MODE_CMD,
	EXIT_MODE_CMD,
	ATTENTION_CMD,
}structed_vdm_command_t;

typedef struct{
	uint32_t command;
	uint8_t length;
	uint32_t data[5];
}vdm_attention_data_t;

void discover_identity_send_polling(void);
#endif
