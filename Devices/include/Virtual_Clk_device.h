#ifndef VIRTUAL_CLK_DEVICE
#define VIRTUAL_CLK_DEVICE


#include "DeviceImp.h"


void VirtualDevice_Process(void);
DeviceInfo* VirtualDevice_Discover(void);
DeviceInfo* VirtualDevice_Init(WoT *WoTIn);


#endif /* VIRTUAL_CLK_DEVICE */
