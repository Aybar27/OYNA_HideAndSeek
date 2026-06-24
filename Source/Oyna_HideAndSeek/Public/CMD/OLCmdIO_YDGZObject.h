#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Types/Types.h"
#include "OLCmdIO_YDGZObject.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FSendPacket, const TArray<uint8>&);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnLaserTriggered, int32 LaserID);
DECLARE_MULTICAST_DELEGATE(FArcadeCoinEvent);
DECLARE_MULTICAST_DELEGATE_OneParam(FButtonPressEvent, int32 ButtonID);

UCLASS()
class OYNA_HIDEANDSEEK_API UOLCmdIO_YDGZObject : public UObject
{
	GENERATED_BODY()

public:
	void InitWorldObject(UObject* InWorldContextObject);

	void BuildAndSendCommand(uint8 Cmd, const TArray<uint8>& Payload);
	void SendRawBytes(const TArray<uint8>& Data);
	
	void CMD0_SendCmd_Line();
	void CMD0_SendCmd_Protocol();
	void CMD0_SendCmd_ModeSwitch();
	void SendFullChineseInit();
	void ProcessIncomingByte(uint8 Value);

	FSendPacket OnSendPacket;

protected:

	void HandleSensorPacket(const uint8* Packet, int32 Len);

	UPROPERTY()
	TWeakObjectPtr<UObject> WorldContextObject = nullptr;
};
