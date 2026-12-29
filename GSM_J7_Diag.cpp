#include "GSM_J7_Diag.h"//Delshadi
#include "MSG_GSM_J7_Diag.h"
#include "ArrayTools.h"
#include "OtherHeader\GSM_J7_Diag_OH.h"
#include "UsefulMethods.h"
#include <string>
#include <cstdlib>

GSM_J7_Diag::GSM_J7_Diag(void)
{
}
GSM_J7_Diag::~GSM_J7_Diag(void)
{
}
bool GSM_J7_Diag::VIN(CommandAdorner* Command)
{     
    byte response[255] = {};
		byte start [2]={0x10,0x03};
	  if ((OBDii.Send_Receive(sizeof(start), start, response, sizeof(response)) == null) || (response[0] == 0x7F))
	    return false;
	  const uint8_t number_of_variable = 1; 
		while (true)
		{
			for (byte i = 0; i < Command->DB->LengthOfSendingFrames; i++)
			{
				CommandAdorner::SendingFrame_ByteArrayFrame_structure* sendFrame = Command_SendingFrames(Command, i);
			  if ((OBDii.Send_Receive(sendFrame->Lengh, sendFrame->ByteFrame, response, sizeof(response)) == null) || (response[0] == 0x7F))
					MarkInvalidVariablesAndSetBody(Command, sendFrame->ExpectingBodyLength, 0);
			  else
					BodyConcat(Command, response, sendFrame->ExpectingBodyLength);
	  	}
		ShowVar var[number_of_variable + 1];
		Setvariables(Command, var, number_of_variable);
		if (!OnGetVariablesData(Command, var))
		{
			if (Manager.BreakFlag)
			{
				Manager.BreakFlag = false;
				Restart();
				return false;
			}
			else
				continue;
		}
		for (u8 i = 0; i < number_of_variable; i++)
		{
			if (!var[i].State.IsChanged)
				continue;
			var[i].State.IsChanged = false;
			CommandAdorner::SendingFrame_ByteArrayFrame_structure* sendFrame = Command_SendingFrames(Command, 0);
			byte send_buff[20] = { 0x2E, sendFrame->ByteFrame[1],sendFrame->ByteFrame[2]};
			switch (i)
			{
			case 0:    			
			{
				memcpy(send_buff + 3,(byte*)var[i].Value,Command->Variables[i]->DB->Length);   			 
				if ((OBDii.Send_Receive(sendFrame->ExpectingBodyLength, send_buff, response, sizeof(response)) == NULL) || (response[0] == 0x7F))
					OnShowMessage_Messages(GSM_J7_Diag_OperationFailed, None, false);
				Sleep(500);
				Restart();
				break;
				}
	  	}	
		}		
	}		
 return true;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool GSM_J7_Diag::WriteFeatureCode(CommandAdorner* Command)
{
  byte response [255]={};
 byte start [2]={0x10,0x03};
 if ((OBDii.Send_Receive(sizeof(start), start, response, sizeof(response)) == null) || (response[0] == 0x7F))
 return false;

  
	byte input[20] = {};

    for (u8 i = 0; i < 20; i++)
    {
			  char MSG[30]={};
        sprintf(MSG, "Enter byte %d (00-FF)", i + 1);
        input[i] = GetHexDataDialog(MSG, 0, 0xFF);
    }
	byte write[23]={0x2E ,0xF1 ,0xA8 ,input[0] ,input[1] ,input[2] ,input[3] ,input[4] ,input[5] ,input[6] ,input[7] ,input[8] ,input[9] ,input[10] ,input[11] ,input[12] ,input[13] ,input[14] ,input[15] ,input[16] ,input[17] ,input[18],input[19]};
	if ((OBDii.Send_Receive(sizeof(write), write, response, sizeof(response)) == null) || (response[0] == 0x7F))
 		return false;
	return true;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


