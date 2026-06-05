
#include <bur/plctypes.h>

#define TRUE 1
#define FALSE 0

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT ProgramInit(void)
{
	IsSimulation = TRUE;
	
	simLevel = 25;
	simTempHeater = 15;
	simTempTank = 15; 
	dt = 0.1; 
	simPosWaterIn = 0.0;
	simPosSteamIn = 0.0;
}

void _CYCLIC ProgramCyclic(void)
{
	LevelTankViz = (USINT)LevelTank.Signal.PrepVal;
	
	ValveHeaterToTankOpened.Signal.Force = IsSimulation;
	ValveHeaterToTankClosed.Signal.Force = IsSimulation;
	ValveOut1Opened.Signal.Force = IsSimulation;
	ValveOut1Closed.Signal.Force = IsSimulation;
	ValveOut2Opened.Signal.Force = IsSimulation;
	ValveOut2Closed.Signal.Force = IsSimulation;
	ValveOut3Opened.Signal.Force = IsSimulation;
	ValveOut3Closed.Signal.Force = IsSimulation;
	
	MotorPumpFB.Signal.Force  = IsSimulation;
	MotorMixerFB.Signal.Force = IsSimulation;
	
	HighLevelAlarm.Signal.Force = IsSimulation;
	TempHeater.Signal.Force     = IsSimulation;
	TempTank.Signal.Force       = IsSimulation;
	TempOut.Signal.Force        = IsSimulation;
	ConsumptionIn.Signal.Force  = IsSimulation;
	ConsumptionOut.Signal.Force = IsSimulation;
	LevelTank.Signal.Force      = IsSimulation;
	PressureOut.Signal.Force    = IsSimulation;

	if (IsSimulation) 
	{
		if (AValveColdWaterMore.Signal.PrepVal) 
		{
			simPosWaterIn += 5;
			AValveColdWaterMore.Signal.PrepVal = FALSE;
		}
		if (AValveColdWaterLess.Signal.PrepVal) 
		{
			simPosWaterIn -= 5;
			AValveColdWaterLess.Signal.PrepVal = FALSE;
		}
		if (simPosWaterIn > 100) simPosWaterIn = 100;
		if (simPosWaterIn < 0)   simPosWaterIn = 0;

		if (AValveSteamMore.Signal.PrepVal) 
		{
			simPosSteamIn += 5;
			AValveSteamMore.Signal.PrepVal = FALSE;
		}
		if (AValveSteamLess.Signal.PrepVal) 
		{
			simPosSteamIn -= 5;
			AValveSteamLess.Signal.PrepVal = FALSE;
		}
		if (simPosSteamIn > 100) simPosSteamIn = 100;
		if (simPosSteamIn < 0)   simPosSteamIn = 0;

		ValveHeaterToTankOpened.Signal.PrepVal = ValveHeaterToTankOpen.Signal.PrepVal;
		ValveHeaterToTankClosed.Signal.PrepVal = !ValveHeaterToTankOpen.Signal.PrepVal;
		
		ValveOut1Opened.Signal.PrepVal = ValveOut1Open.Signal.PrepVal;
		ValveOut1Closed.Signal.PrepVal = !ValveOut1Open.Signal.PrepVal;
		
		ValveOut2Opened.Signal.PrepVal = ValveOut2Open.Signal.PrepVal;
		ValveOut2Closed.Signal.PrepVal = !ValveOut2Open.Signal.PrepVal;
		
		ValveOut3Opened.Signal.PrepVal = ValveOut3Open.Signal.PrepVal;
		ValveOut3Closed.Signal.PrepVal = !ValveOut3Open.Signal.PrepVal;

		MotorPumpFB.Signal.PrepVal  = MotorPumpRun.Signal.PrepVal;
		MotorMixerFB.Signal.PrepVal = MotorMixerRun.Signal.PrepVal;

		flowIn = 0;
		if (ValveHeaterToTankOpen.Signal.PrepVal == TRUE) 
		{
			flowIn = simPosWaterIn * 0.05;
		} 
		else 
		{
			flowIn = 0;
		}
		ConsumptionIn.Signal.PrepVal = flowIn;

		steamPower = simPosSteamIn * 1.5; 
		simTempHeater = (flowIn > 0.1) ? (15 + (steamPower / flowIn)) : (simTempHeater + ((steamPower > 0.5 ? 5 : -0.5) * dt));
		if (simTempHeater > 100) simTempHeater = 100;
		if (simTempHeater < 15)  simTempHeater = 15;
		TempHeater.Signal.PrepVal = simTempHeater;

		openOut = ValveOut1Open.Signal.PrepVal + ValveOut2Open.Signal.PrepVal + ValveOut3Open.Signal.PrepVal;
		flowOut = (MotorPumpRun.Signal.PrepVal && openOut > 0) ? (openOut * 1.2) : 0;
		ConsumptionOut.Signal.PrepVal = flowOut;

		simLevel += (flowIn - flowOut) * dt;
		if (simLevel > 100) simLevel = 100;
		if (simLevel < 0)   simLevel = 0;
		LevelTank.Signal.PrepVal = simLevel;
		HighLevelAlarm.Signal.PrepVal = (simLevel >= 92);

		simTempTank += (flowIn * (simTempHeater - simTempTank) / (simLevel + 0.1)) * dt * (MotorMixerRun.Signal.PrepVal ? 1 : 0.15);
		simTempTank -= 0.005 * dt;
		if (simTempTank < 15) simTempTank = 15;
		TempTank.Signal.PrepVal = simTempTank;

		PressureOut.Signal.PrepVal = MotorPumpRun.Signal.PrepVal ? ((openOut == 0) ? 6 : (3.5 - (openOut * 0.5))) : 0;
		TempOut.Signal.PrepVal = MotorPumpRun.Signal.PrepVal ? simTempTank : 15;
	}

	DOSignalHandling(&AValveSteamMore);
	DOSignalHandling(&AValveSteamLess);
	DOSignalHandling(&AValveColdWaterMore);
	DOSignalHandling(&AValveColdWaterLess);
	DOSignalHandling(&ValveHeaterToTankOpen);
	DOSignalHandling(&ValveOut1Open);
	DOSignalHandling(&ValveOut2Open);
	DOSignalHandling(&ValveOut3Open);
	DOSignalHandling(&MotorPumpRun);
	DOSignalHandling(&MotorMixerRun);
}

void _EXIT ProgramExit(void)
{

}

