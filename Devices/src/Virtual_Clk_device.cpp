#include "DeviceImp.h"
#include "WoTProperty.h"
#include "WoTAction.h"
#include "WoTEvent.h"

#include "Logger.h"
#include "WoT.h"
#include "WoTThing.h"
#include "Virtual_Clk.h"
#include "Virtual_Clk_device.h"


Virtual_Clk Virtual_Clock;
DeviceInfo Virtual_Device[5];


void VirtualDevice_Process(void)
{
    // Virtual_Clock.Process();
}

DeviceInfo* VirtualDevice_Discover(void)
{
    std::string CmdString;
}

DeviceInfo* VirtualDevice_Init(WoT *WoTIn)
{

    VirtualDevice_Discover();
    Virtual_Clock.Initialize(WoTIn, &Virtual_Device[0]);

    return (&Virtual_Device[0]);
}