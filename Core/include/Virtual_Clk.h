#ifndef VIRTUAL_CLK
#define VIRTUAL_CLK

#include <stdint.h>
#include <unistd.h>
#include <string>
#include "WoT.h"
#include "DeviceImp.h"

using namespace std;
#define LOGGER_COMP_VIRTUAL "VIRTUAL_DEVICE"
class Virtual_Clk
{
    private:

    public:
        std::string on();
        std::string off();
        std::string getEmeter();
        std::string getInfo();
        std::string eraseEmeterStats();
        std::string setLedOff();
        std::string setLedOn();
        std::string countDown(uint16_t seconds, bool act);
        std::string setOutput(bool status);
        std::string setLED(bool status);
        bool Initialize(WoT *WoTIn, DeviceInfo *TpLink_Plug_In);
        void Process(void);
        std::string sendCmd(std::string cmd);    
        int SerializeCmd(std::string cmd, char *SerializedData);
        int GetProperty(DeviceInfo *DevicesCached,int PropertyID);
        void SetProperty(int PropertyID, int PropertyValue);
        int Serialize(char *SerializedData, char *SendData, int SendDataLen);
        int Serialize(char *SerializedData, int PropertyID, int PropertyData);
        int DeSerialize(char *ReceiveData, int ReceiveDataLen);
        int DeSerialize(char *ReceiveData, int PropertyID, int *PropertyData);
        static void Prop1WriteHandler(std::string ThingId, std::string PropId,ThingInteractionValueType ValueType, ThingInteractionValue *input);
        static ThingInteractionValueType Prop1ReadHandler(std::string ThingId, std::string PropId,ThingInteractionValue *output);
        static void Prop2WriteHandler(std::string ThingId, std::string PropId,ThingInteractionValueType ValueType, ThingInteractionValue *input);
        static ThingInteractionValueType Prop2ReadHandler(std::string ThingId, std::string PropId,ThingInteractionValue *output);
};

#endif /* VIRTUAL_CLK */
