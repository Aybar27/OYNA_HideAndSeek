#include "CMD/OLCmdIO_YDGZObject.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Systems/OLMain.h"

void UOLCmdIO_YDGZObject::InitWorldObject(UObject* InWorldContextObject)
{
	WorldContextObject = InWorldContextObject;
}

void UOLCmdIO_YDGZObject::BuildAndSendCommand(uint8 Cmd, const TArray<uint8>& Payload)
{
	
}

void UOLCmdIO_YDGZObject::SendRawBytes(const TArray<uint8>& Data)
{
	if (OnSendPacket.IsBound())
		OnSendPacket.Broadcast(Data);
}

void UOLCmdIO_YDGZObject::CMD0_SendCmd_ModeSwitch()
{
	
}

void UOLCmdIO_YDGZObject::CMD0_SendCmd_Line()
{
}

void UOLCmdIO_YDGZObject::SendFullChineseInit()
{
	
}

void UOLCmdIO_YDGZObject::CMD0_SendCmd_Protocol()
{
}

void UOLCmdIO_YDGZObject::ProcessIncomingByte(uint8 Value)
{
}

void UOLCmdIO_YDGZObject::HandleSensorPacket(const uint8* Packet, int32 Len)
{
}

