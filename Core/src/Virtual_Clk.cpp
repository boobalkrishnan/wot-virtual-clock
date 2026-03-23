#include <stdint.h>
#include <unistd.h>
#include <pthread.h>
#include <ctime> // Import the ctime library
#include <chrono>
#include <sys/time.h>
#include <mutex>
#include "Logger.h"
#include "WoT.h"
#include "WoTThing.h"
#include "WoTProperty.h"
#include "WoTAction.h"
#include "WoTEvent.h"
#include "Virtual_Clk.h"

using namespace std;

static WoT *WoTRef;

ExposedThing ThingVirtual_Clk;
ThingProperty Virtual_ClkProperty1;
ThingProperty Virtual_ClkProperty2;
static mutex readMutex;
static Logger* pLogger = NULL; // Create the object pointer for Logger Class
// pthread_t device_thread;
// unsigned int DeviceIndex;
static void *deviceThreadHelper(void * context);
static bool Prop1Value;
static bool Prop2Value;
static bool presValue=0;

void Prop1WriteHandler(ThingInteractionValue *input);
ThingInteractionValueType Prop1ReadHandler(ThingInteractionValue *output);
void Prop2WriteHandler(ThingInteractionValue *input);
ThingInteractionValueType Prop2ReadHandler(ThingInteractionValue *output);

using namespace std;


void Virtual_Clk::SetProperty(int PropertyID, int PropertyValue)
{
    std::string CmdString;
    char SerializedData[1024];
    char DeSerializedData[1024];

    int SerializedLength;
    // DeviceWiFiInfo *DevicesWiFiCached = static_cast<DeviceWiFiInfo*>(DevicesCached);
    cout << "Virtual_Clk::SetProperty=" << PropertyID << endl; 
    cout << "Virtual_Clk::SetProperty=" << PropertyValue << endl;
    if (PropertyID == 0x01)
    {
        // CmdString = setOutput(bool(PropertyValue));
    }
    else if (PropertyID == 0x02)
    {
        // CmdString = setLED(bool(PropertyValue));
    }
    // energyPlug.SetupIP("192.168.4.2",9999,&MyESP);
    cout << "CmdString=" << CmdString << endl;
    // SerializedLength=energyPlug.Serialize((char *) &CmdString,PropertyID, PropertyValue);

    // AdapterInUse.sendCmd(SerializedData,DeSerializedData, CmdString.length());
    // DeSerialize(DeSerializedData, 1024);
    std::cout<< "decrypted message:" << DeSerializedData<<std::endl;
}

void Virtual_Clk::Prop1WriteHandler(std::string ThingId, std::string PropId, ThingInteractionValueType ValueType, ThingInteractionValue *input)
{
    // Set the system time
    struct timeval tv;
    time_t new_time = input->integer;
    tv.tv_sec = new_time/1000;
    tv.tv_usec = (new_time % 1000) * 1000; // Microseconds, set to 0 for simplicity
    pLogger->PrintLog(LOG_LEVEL_DEBUG, LOGGER_COMP_VIRTUAL,"Timestamp: ",input->integer);

    if (settimeofday(&tv, nullptr) == 0) {
        pLogger->PrintLog(LOG_LEVEL_DEBUG, LOGGER_COMP_VIRTUAL,"Time successfully set to : ",new_time);
        // std::cout << "Time successfully set to " << new_time << " (epoch time)" << std::endl;

        // Verify the set time
        time_t current_time;
        time(&current_time);
        // std::cout << "Current time: " << current_time << " (epoch time)" << std::endl;
    } else {
        pLogger->PrintLog(LOG_LEVEL_DEBUG, LOGGER_COMP_VIRTUAL,"Error setting time");
        // std::cerr << "Error setting time." << std::endl;
    }   
    // cout << input->boolean << endl;
    // readMutex.lock();
    // Prop1Value = input->boolean;
    // TpLink_PlugTemp.SetProperty(1,Prop1Value);
    // readMutex.unlock();
}

ThingInteractionValueType Virtual_Clk::Prop1ReadHandler(std::string ThingId, std::string PropId, ThingInteractionValue *output)
{
	time_t curr_time;
	curr_time = time(NULL);
	tm *tm_local = localtime(&curr_time);

    readMutex.lock();
    output->integer = curr_time;
    readMutex.unlock();
    pLogger->PrintLog(LOG_LEVEL_DEBUG, LOGGER_COMP_VIRTUAL,"Size of time_t:",sizeof(time_t));
    return(VAL_INTEGER);
}

void Virtual_Clk::Prop2WriteHandler(std::string ThingId, std::string PropId, ThingInteractionValueType ValueType, ThingInteractionValue *input)
{

    cout << input->boolean << endl;
    Prop2Value = input->boolean;
    // TpLink_PlugTemp.SetProperty(0,Prop1Value);
}

ThingInteractionValueType Virtual_Clk::Prop2ReadHandler(std::string ThingId, std::string PropId, ThingInteractionValue *output)
{
    // Get the current time from the system clock
    auto now = chrono::system_clock::now();
    // Convert the current time to time since epoch
    auto duration = now.time_since_epoch();
    // Convert duration to milliseconds
    auto milliseconds = chrono::duration_cast<chrono::milliseconds>(duration).count();
    // Print the result
    pLogger->PrintLog(LOG_LEVEL_DEBUG, LOGGER_COMP_VIRTUAL,"Current time in milliseconds is: " , milliseconds);
    // sleep(3);
    readMutex.lock();
    output->integer = milliseconds;
    readMutex.unlock();
    // cout << output->integer << endl;
    return(VAL_INTEGER);
}

bool Virtual_Clk::Initialize(WoT *WoTIn, DeviceInfo *Virtual_Clock_In)
{
    unsigned int thingNo = 1;
    Prop1Value=0;
    Prop2Value=0;
    unsigned char prop_return;
    std::string CmdString;
    char SerializedData[1024];
    char DeSerializedData[1024];
    pLogger = Logger::getInstance();
	pLogger->PrintLog(LOG_LEVEL_DEBUG, LOGGER_COMP_VIRTUAL,":Initializing");
    WoTRef = WoTIn;
    std::string id = "VirtualClk";
    std::string context = "VirtualClk";
    std::string title = "VirtualClk";
    std::string type="VirtualClk";
    //TpLink_Plug.Initialize(thingNo,context, id,title,"SmartPlug");
    Virtual_Clock_In->DeviceID=0x01;
    Virtual_Clock_In->DeviceName = "Virtual Clock";
    Virtual_Clock_In->DeviceNetwork = DeviceNetworkEnum::Device_WiFi;
    Virtual_Clock_In->DeviceVendor = DeviceVendorEnum::DeviceVendor_TpLink;
    Virtual_Clock_In->DeviceProtocol = DeviceProtocolEnum::DeviceProtocol_UDP;
    Virtual_Clock_In->DeviceType = DeviceTypeEnum::Device_Plug;
    Virtual_Clock_In->DeviceIP = "";
    Virtual_Clock_In->DeviceSrcPort = 9998;
    Virtual_Clock_In->DeviceDesPort = 9999;
    Virtual_Clock_In->DeviceMAC = "00:00:00:00:00:00";

    Virtual_ClkProperty1.Initialize("Time1", "integer", true);
    Virtual_ClkProperty2.Initialize("Time2", "integer", true);
    ThingVirtual_Clk.Initialize(1,id,title,type);
    pLogger->PrintLog(LOG_LEVEL_DEBUG, LOGGER_COMP_VIRTUAL,"Virtual Device ID:",ThingVirtual_Clk.id.c_str());
    prop_return = ThingVirtual_Clk.addProperty(&Virtual_ClkProperty1);
    ThingVirtual_Clk.setPropertyWriteHandler(prop_return,Prop1WriteHandler);
    ThingVirtual_Clk.setPropertyReadHandler(prop_return,Prop1ReadHandler);
    prop_return = ThingVirtual_Clk.addProperty(&Virtual_ClkProperty2);
    ThingVirtual_Clk.setPropertyWriteHandler(prop_return,Prop2WriteHandler);
    ThingVirtual_Clk.setPropertyReadHandler(prop_return,Prop2ReadHandler);
    WoTRef->AddThing(&ThingVirtual_Clk);
    
    // CmdString = getInfo();
    // cout << "CmdString=" << CmdString << endl;
    // // SerializedLength=energyPlug.Serialize((char *) &CmdString,PropertyID, PropertyValue);
    // encryptWithHeader(SerializedData, const_cast<char *>(CmdString.c_str()), CmdString.length());
    // AdapterInUse.sendCmd(SerializedData,DeSerializedData, CmdString.length());
    // // AdapterInUse = AdapterIn;
    // // AdapterInUse->DevicesInit(DevicesList[0],1);
	// // pthread_create (&device_thread, NULL, Devicerun, NULL);
    // DeSerialize(DeSerializedData, 1024);
    // std::cout<< "decrypted message:" << DeSerializedData<<std::endl;
}


int Virtual_Clk::SerializeCmd(std::string cmd, char *SerializedData)
{
    int length = cmd.length();
    std::cout<< "Command:" << cmd <<std::endl;

    std::string encryptedMsg(SerializedData);
    // std::cout<< "message:" << cmd <<std::endl;
    std::cout<< "encrypted message:" << encryptedMsg<<std::endl;
    // uint16_t SendStatus = MyTpLinkESP->Send(encrypted,response, length);
    // std::cout<< "SendStatus:" << SendStatus <<std::endl;
    return length;
}