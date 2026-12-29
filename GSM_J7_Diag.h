#ifndef __GSM_J7_DIAG_H
#define __GSM_J7_DIAG_H

#include "rayanmessage.h"
#include "Algorithm.h"

class GSM_J7_Diag : public BaseAlgorithm
{
public:
	virtual bool InternalSwitchCase(CommandAdorner* Command);
	const static u16 Class_ID;
	GSM_J7_Diag(void);
	~GSM_J7_Diag(void);
  
  bool VIN(CommandAdorner* Command);
  bool WriteFeatureCode (CommandAdorner* Command);
  bool Keyboard_Actuator(CommandAdorner* Command);
private:
bool delay_exitsuported(u32 delay, char* msg, bool show_timer);	
};
#endif //__GSM_J7_Diag_H
