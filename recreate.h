#ifndef PFC_ALL_DEFINES_H
#define PFC_ALL_DEFINES_H

#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "c2000ware_libraries.h"
#include "stdio.h"
#include "math.h"
#include "spll_1ph_sogi.h"
#include "inc/hw_types.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h> // Required for memcpy
#include "DCLF32.h"

#define TTPLPFC_LOW_FREQ_PWM_BASE                   EPWM1_BASE
#define TTPLPFC_LOW_FREQ_PWM_H_GPIO                 0
#define TTPLPFC_LOW_FREQ_PWM_H_GPIO_PIN_CONFIG      GPIO_0_EPWM1A
#define TTPLPFC_LOW_FREQ_PWM_L_GPIO                 1
#define TTPLPFC_LOW_FREQ_PWM_L_GPIO_PIN_CONFIG      GPIO_1_EPWM1B

#define TTPLPFC_HIGH_FREQ_PWM_BASE                  EPWM3_BASE
#define TTPLPFC_HIGH_FREQ_PWM_H_GPIO                4
#define TTPLPFC_HIGH_FREQ_PWM_H_GPIO_PIN_CONFIG     GPIO_4_EPWM3A
#define TTPLPFC_HIGH_FREQ_PWM_L_GPIO                5
#define TTPLPFC_HIGH_FREQ_PWM_L_GPIO_PIN_CONFIG     GPIO_5_EPWM3B

//
// pwm period , dead band ,
//
#define PI_VALUE (float32_t) 3.141592653589
#define PWMSYSCLOCK_FREQ (100*1000000)
#define TTPLPFC_PFC_PWM_SWITCHING_FREQUENCY ((float32_t)50*1000)
#define TTPLPFC_PFC_PWM_PERIOD ((PWMSYSCLOCK_FREQ)/(TTPLPFC_PFC_PWM_SWITCHING_FREQUENCY))
// Deadband limits
#define TTPLPFC_HIGH_FREQ_PWM_DEADBAND_RED_MIN_COUNT 10
#define TTPLPFC_HIGH_FREQ_PWM_DEADBAND_RED_MAX_COUNT 500

#define TTPLPFC_PFC_DEADBAND_RED_HS_US (float32_t) 0.2
#define TTPLPFC_PFC_DEADBAND_FED_HS_US (float32_t) 0.2

#define TTPLPFC_HIGH_FREQ_PWM_DEADBAND_FED_COUNT (int)((float32_t)TTPLPFC_PFC_DEADBAND_FED_HS_US*(float32_t)PWMSYSCLOCK_FREQ*(float32_t)0.000001)
#define TTPLPFC_HIGH_FREQ_PWM_DEADBAND_RED_COUNT (int)((float32_t)TTPLPFC_PFC_DEADBAND_RED_HS_US*(float32_t)PWMSYSCLOCK_FREQ*(float32_t)0.000001)

#define TTPLPFC_CONTROL_ISR_FREQUENCY ((TTPLPFC_PFC_PWM_SWITCHING_FREQUENCY)/(TTPLPFC_CNTRL_ISR_FREQ_RATIO))
#define	TTPLPFC_CNTRL_ISR_FREQ_RATIO	1
#define TTPLPFC_VOLTAGE_LOOP_RUN_RATIO	1

#define TTPLPFC_VAC_MAX_SENSE_VOLT       (float32_t) 339.89 // this value is changed make that similar to that 462.66
#define TTPLPFC_VDCBUS_MAX_SENSE_VOLT    (float32_t) 499.18 // this value is changed  
#define TTPLPFC_IL_MAX_SENSE_AMPS         (float32_t) 25.47
#define TTPLPFC_IL_TRIP_LIMIT_AMPS        (float32_t) 22
#define TTPLPFC_VAC_TYPICAL_VOLT         (float32_t) 120
#define TTPLPFC_VBUS_TYPICAL_VOLT 		(float32_t) 380

#define TTPLPFC_PFC_INDUCTOR_VALUE  ((float32_t)0.5*0.001)
#define TTPLPFC_NON_LINEAR_V_LOOP_KP_MULTIPLIER ((float32_t) 5.0)

//
//B5--> ADC related
//
#define TTPLPFC_VACL_ADC_MODULE          ADCB_BASE
#define TTPLPFC_VACL_ADC_SOC_NO_1        ADC_SOC_NUMBER0
#define TTPLPFC_VACL_ADC_SOC_NO_2        ADC_SOC_NUMBER1
#define TTPLPFC_VACL_ADC_PIN             ADC_CH_ADCIN5
#define TTPLPFC_VACL_ADC_TRIG_SOURCE_1   ADC_TRIGGER_EPWM3_SOCA
#define TTPLPFC_VACL_ADC_TRIG_SOURCE_2   ADC_TRIGGER_EPWM3_SOCA
#define TTPLPFC_VACL_ADC_ACQPS_SYS_CLKS  40
#define TTPLPFC_VACL_ADCRESULTREGBASE    ADCBRESULT_BASE


//
//C5-->amplifier AC_CUR_SENS for Iin_sense
//
#define TTPLPFC_IL_ADC_MODULE           ADCC_BASE
#define TTPLPFC_IL_ADC_SOC_NO_1         ADC_SOC_NUMBER0
#define TTPLPFC_IL_ADC_SOC_NO_2         ADC_SOC_NUMBER1
#define TTPLPFC_IL_ADC_PIN              ADC_CH_ADCIN5
#define TTPLPFC_IL_ADC_TRIG_SOURCE_1    ADC_TRIGGER_EPWM3_SOCA
#define TTPLPFC_IL_ADC_TRIG_SOURCE_2    ADC_TRIGGER_EPWM3_SOCA
#define TTPLPFC_IL_ADC_ACQPS_SYS_CLKS   40
#define TTPLPFC_IL_ADCRESULTREGBASE     ADCCRESULT_BASE

//
//A5-->VBUS-sense
//
#define TTPLPFC_VBUS_ADC_MODULE         ADCA_BASE
#define TTPLPFC_VBUS_ADC_SOC_NO_1       ADC_SOC_NUMBER2
#define TTPLPFC_VBUS_ADC_SOC_NO_2       ADC_SOC_NUMBER3
#define TTPLPFC_VBUS_ADC_PIN            ADC_CH_ADCIN5
#define TTPLPFC_VBUS_ADC_TRIG_SOURCE_1  ADC_TRIGGER_EPWM3_SOCA
#define TTPLPFC_VBUS_ADC_TRIG_SOURCE_2  ADC_TRIGGER_EPWM3_SOCA
#define TTPLPFC_VBUS_ADC_ACQPS_SYS_CLKS 40
#define TTPLPFC_VBUS_ADCRESULTREGBASE   ADCARESULT_BASE

//
//profiling & gpio
//
#define TTPLPFC_GPIO_PROFILING1              10
#define TTPLPFC_GPIO_PROFILING1_SET          GPIO_GPASET_GPIO10 // GPASET = GPIO portA set (make high)
#define TTPLPFC_GPIO_PROFILING1_CLEAR        GPIO_GPACLEAR_GPIO10
#define TTPLPFC_GPIO_PROFILING1_PIN_CONFIG   GPIO_10_GPIO10

#define TTPLPFC_GPIO_PROFILING2              11
#define TTPLPFC_GPIO_PROFILING2_SET          GPIO_GPASET_GPIO11
#define TTPLPFC_GPIO_PROFILING2_CLEAR        GPIO_GPACLEAR_GPIO11
#define TTPLPFC_GPIO_PROFILING2_PIN_CONFIG   GPIO_11_GPIO11

#define TTPLPFC_GPIO_RELAY                   16
#define TTPLPFC_GPIO_RELAY_SET               GPIO_GPASET_GPIO16
#define TTPLPFC_GPIO_RELAY_CLEAR             GPIO_GPACLEAR_GPIO16
#define TTPLPFC_GPIO_RELAY_PIN_CONFIG        GPIO_16_GPIO16
/******************************OCP related******************************/
#define TTPLPFC_BOARD_PROTECTION_IL 1
#define TTPLPFC_BOARD_PROTECTION_IL_CMPSS_BASE               CMPSS3_BASE
#define TTPLPFC_BOARD_PROTECTION_IL_XBAR_MUX                 XBAR_MUX04
#define TTPLPFC_BOARD_PROTECTION_IL_XBAR_MUX_VAL             XBAR_EPWM_MUX04_CMPSS3_CTRIPH_OR_L

/*************************Interrupt related************************/
#define TTPLPFC_C28x_CONTROLISR_INTERRUPT_PIE_GROUP_NO INTERRUPT_ACK_GROUP3
#define TTPLPFC_C28x_TENKHZISR_INTERRUPT_PIE_GROUP_NO INTERRUPT_CPU_INT14

#define TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE EPWM1_BASE
#define TTPLPFC_C28x_CONTROLISR_INTERRUPT INT_EPWM1

#define TTPLPFC_INSTRUMENTATION_ISR_FREQUENCY 10000
#define TTPLPFC_C28x_INSTRUMENTATION_INTERRUPT_TRIG_CPUTIMER_BASE CPUTIMER2_BASE
#define TTPLPFC_C28x_INSTRUMENTATION_INTERRUPT INT_TIMER2

/*************************REF Compensation related************************/
#define TTPLPFC_INPUT_CAP_COMPENSATION           1
#define TTPLPFC_HIGH_LINE_INPUT_CAP_COMP_ADJUST ((float32_t)-0.006)
#define TTPLPFC_LOW_LINE_INPUT_CAP_COMP_ADJUST  ((float32_t)-0.003)
/*******************************HAL_Timer*******************************/
#define TTPLPFC_GET_TASK_A_TIMER_OVERFLOW_STATUS CPUTimer_getTimerOverflowStatus(CPUTIMER0_BASE)
#define TTPLPFC_CLEAR_TASK_A_TIMER_OVERFLOW_FLAG CPUTimer_clearOverflowFlag(CPUTIMER0_BASE)

#define TTPLPFC_GET_TASK_B_TIMER_OVERFLOW_STATUS CPUTimer_getTimerOverflowStatus(CPUTIMER1_BASE)
#define TTPLPFC_CLEAR_TASK_B_TIMER_OVERFLOW_FLAG CPUTimer_clearOverflowFlag(CPUTIMER1_BASE)
//
//control loop
//
// Current Loop (Fast Loop)
// KP is halved to maintain bandwidth margin at lower frequency
#define TTPLPFC_GI_PI_KP    (float32_t) 0.4000000000
// KI remains unchanged (slower loop perfectly offsets the lower bandwidth)
#define TTPLPFC_GI_PI_KI    (float32_t) 0.0400000000

// Voltage Loop (Slow Loop)
// KP remains unchanged
#define TTPLPFC_GV_PI_KP    (float32_t) 1.2004499882  
// KI is doubled to achieve the same integration per second at half the sample rate
#define TTPLPFC_GV_PI_KI    (float32_t) 0.0004000236

#define TTPLPFC_GI_PI_MAX   ((float32_t) 1.0)
#define TTPLPFC_GI_PI_MIN   ((float32_t) -1.0)

#define TTPLPFC_GV_PI_MAX   ((float32_t) 0.7)
#define TTPLPFC_GV_PI_MIN   ((float32_t) -0.02)
//
//filter
//
#define EMAVG_MACRO(in, out, multiplier) out = ((in - out) * multiplier) + out;
//
//DCL defines
#define TTPLPFC_GI DCL_PI
// GI on C28x ,run DCL_PI routine written in assembly
#define GI_RUN DCL_runPI_C1
#define TTPLPFC_GV DCL_PI
// TTPLPFC_gv on C28x, run DCL_PI routine written in assembly
#define GV_RUN DCL_runPI_C4
#define TTPLPFC_NOTCH_2P2Z DCL_DF22
// notch filter on C28x, run DCL_DF22 routine written in assembly
#define NOTCH_2P2Z_RUN DCL_runDF22_C1

//
//ADC scale factor
//
#define TTPLPFC_ADC_PU_SCALE_FACTOR      (float32_t)(0.000244140625)//1/4096

// Zero Crossing Thresholds
#define PWM_SWITCHING_NZC1 (float32_t)0.05
#define PWM_SWITCHING_NZC2 (float32_t)-0.05
#define PWM_SWITCHING_PZC1 (float32_t)-0.05
#define PWM_SWITCHING_PZC2 (float32_t)0.05

//
//others
//
#define GRID_FREQ           50.0f
// PWM Scheduler & Blanking
#define BLANKING_ANGLE_RAD  0.0785f    // Phase angle for 500us blanking at 50Hz
#define PI_VAL              3.14159265f
#define TWO_PI_VAL          6.2831853f

extern uint16_t RamfuncsLoadStart;
extern uint16_t RamfuncsLoadSize;
extern uint16_t RamfuncsRunStart;

typedef union{
    enum
    {
        boardState_OFF = 0,
        boardState_CheckACInput = 1,
        boardState_RlyConnect = 2,
        boardState_PowerStageON = 3,
        boardState_TripCondition = 4,
    }enum_boardState;
    int32_t pad;
}TTPLPFC_boardState;

extern TTPLPFC_boardState TTPLPFC_board_State;

typedef union{
    enum
    {
        boardStatus_Idle = 0,
        boardStatus_NoFault = 1,
        boardStatus_OverCurrentTrip = 2,
        boardStatus_EmulatorStopTrip = 3,
        boardStatus_OverVoltageTrip = 4,
        boardStatus_InputUnderVoltageTrip = 5,
    }enum_boardStatus;
    int32_t pad;
}TTPLPFC_boardStatus;

extern TTPLPFC_boardStatus TTPLPFC_board_Status;

typedef union{
    enum
    {
        pwmSwState_normalOperation = 0,
        pwmSwState_positiveHalf = 1,
        pwmSwState_negativeZeroCrossing1 = 2,
        pwmSwState_negativeZeroCrossing2 = 3,
        pwmSwState_negativeZeroCrossing3 = 4,
        pwmSwState_negativeHalf = 5,
        pwmSwState_positiveZeroCrossing1 = 6,
        pwmSwState_positiveZeroCrossing2 = 7,
        pwmSwState_positiveZeroCrossing3 = 8,
        pwmSwState_defaultState = 9,
    }enum_pwmSwState;
    int32_t pad;
}TTPLPFC_pwmSwState;

extern TTPLPFC_pwmSwState TTPLPFC_pwm_SwState;

extern volatile float32_t TTPLPFC_dutyPU, TTPLPFC_dutyPU_DC;
extern volatile float32_t TTPLPFC_thetaOffset_pu;
//
// RAMP to generate forced angle when grid is not present
//
//
//PI regulator
//
extern volatile TTPLPFC_GI TTPLPFC_gi;
extern volatile TTPLPFC_GV TTPLPFC_gv;
//
//SPLL
//
extern SPLL_1PH_SOGI TTPLPFC_spll1;
extern TTPLPFC_NOTCH_2P2Z TTPLPFC_notch1, TTPLPFC_notch2;

//
//DBRED&DBFED
//
extern uint32_t TTPLPFC_dbRED_SetValue_ticks;
extern uint32_t TTPLPFC_dbRED_SetValue_Temp_ticks;
extern volatile uint32_t TTPLPFC_dbFED_SetValue_ticks;
extern uint32_t TTPLPFC_dbRED_Min_ticks;
extern uint32_t TTPLPFC_dbRED_Max_ticks;

//
// Control Variables
// AC Current Measurement
//
extern volatile float32_t TTPLPFC_ac_cur_sensed_pu, TTPLPFC_iLVrefMeas_pu;
extern volatile float32_t TTPLPFC_ac_cur_ref_pu;
extern float32_t TTPLPFC_iLMeasScaled_Amps;
extern float32_t TTPLPFC_iLMeasOffset_pu;
extern float32_t TTPLPFC_ac_cur_ref_inst_pu, TTPLPFC_ac_cur_ref_inst_prev_pu;

//
// Output Voltage measurement
//
extern volatile float32_t TTPLPFC_vBus_sensed_pu;
extern float32_t TTPLPFC_vBusMeasOffset_pu;
extern float32_t TTPLPFC_vBusRef_pu;
extern float32_t TTPLPFC_vBus_sensedFiltered_notch1;
extern float32_t TTPLPFC_vBus_sensedFiltered_notch2;

//
//Input voltage measurement
//
extern volatile float32_t TTPLPFC_ac_L_sensed_pu,
                          TTPLPFC_ac_N_sensed_pu, TTPLPFC_ac_vol_sensed_pu;
extern float32_t TTPLPFC_vACLMeasOffset_pu,
                 TTPLPFC_vACNMeasOffset_pu, TTPLPFC_vACMeasOffset_pu;

//
// per unit duty value
//
extern volatile float32_t TTPLPFC_dutyPU, TTPLPFC_dutyPU_DC;
extern volatile float32_t TTPLPFC_thetaOffset_pu;
extern volatile float32_t TTPLPFC_thetaOffset_pu;

//
// Flags for clearing trips and closing the loops and the Relay
//
extern volatile int32_t TTPLPFC_relayConnect;
extern int32_t TTPLPFC_closeGiLoop, TTPLPFC_closeGvLoop;
extern int32_t TTPLPFC_autoStartSlew, TTPLPFC_firstTimeGvLoop;

extern volatile int16_t TTPLPFC_initializationFlag;

//
// Display Values
//
extern volatile float32_t TTPLPFC_guiVbus_Volts;
extern float32_t TTPLPFC_guiVbusMax_Volts;
extern float32_t TTPLPFC_guiACFreq_Hz;
extern float32_t TTPLPFC_guiPrms_W;
extern float32_t TTPLPFC_guiIrms_Amps;
extern volatile float32_t TTPLPFC_guiVrms_Volts;
extern volatile float32_t TTPLPFC_guiVrms_Volts_pu;
extern float32_t TTPLPFC_guiVavg_Volts;
extern float32_t TTPLPFC_guiFreqAvg_Hz;
extern float32_t TTPLPFC_guiVema_Volts;
extern float32_t TTPLPFC_ac_volRmsEma_sensed_Volts;
extern float32_t TTPLPFC_guiVin_Volts;


// Globals, these are not config parameters, user are not required to edit them
//
extern uint16_t TTPLPFC_txEventSts, TTPLPFC_rxEventSts;

//
// Flags for detecting ZCD
//
extern volatile float32_t TTPLPFC_acSine;
extern float32_t TTPLPFC_acSine_Prev;
extern float32_t TTPLPFC_threshold_PZC1, TTPLPFC_threshold_PZC2;
extern float32_t TTPLPFC_threshold_NZC1, TTPLPFC_threshold_NZC2;

//
// 1 if using non linear voltage loop, 0 otherwise
//
extern uint32_t TTPLPFC_nonLinearVoltageLoopFlag;

//
// Filtered DC bus measurement
//
extern float32_t TTPLPFC_vBusAvg_pu;
extern float32_t TTPLPFC_vACRmsMeasAvg_pu;

extern float32_t TTPLPFC_inductor_voltage_drop_feedforward;

//
//voltage set point
//
extern float32_t  TTPLPFC_vBusRefSlewed_pu;

//
//Other display Values
//
extern float32_t TTPLPFC_guiIL_Amps;
extern float32_t TTPLPFC_guiPowerFactor;
extern float32_t TTPLPFC_guiVA_VA;

//
//Soft start in pwmSwState switch
//
extern float32_t TTPLPFC_softStartDuty_ticks;
extern int32_t TTPLPFC_stateSlew;
extern int32_t TTPLPFC_stateSlewMax;
extern volatile uint32_t TTPLPFC_softStartDeadBandFED_ticks;

//
//Controller output.
//
extern volatile float32_t TTPLPFC_gi_out;
extern float32_t TTPLPFC_gv_out, TTPLPFC_gi_pi_ki;

//
//Filter BUS voltage sensed result.
//Status flags.
//
extern volatile float32_t TTPLPFC_vBusMeasBuff_pu[10];
extern float32_t TTPLPFC_vBusMeasFiltered_pu;
extern int32_t TTPLPFC_vBusMeasBuffIndex;

//
//SPLL result. Vin direction.
//
extern float32_t TTPLPFC_spll_sine, TTPLPFC_spll_cosine;
extern int32_t TTPLPFC_ac_sign_filtered;

//
//Voltage loop flag.
//
extern float32_t TTPLPFC_vBusError_pu;

extern float32_t TTPLPFC_phase2ScaleFactor;

//
//LLC shutdown.
//
extern int16_t TTPLPFC_llcShutdownFlag;

//
//Relay control.
//
extern uint16_t TTPLPFC_relay_count;
extern float32_t TTPLPFC_k1;
extern float32_t TTPLPFC_k2;

//
// --- FUNCTION PROTOTYPES ---
//
void cputimer_init(void);
void TTPLPFC_HAL_setupPWM(uint32_t base1, uint32_t base3, uint16_t pwm_period_ticks, uint16_t pwm_dbred_ticks, uint16_t pwm_dbfed_ticks);
void TTPLPFC_setupADC(void);
void TTPLPFC_setupProfilingGPIO(void);

void TTPLPFC_setupRelayGPIO(void);
void TTPLPFC_HAL_setupTrigForADC(uint32_t base);
void TTPLPFC_globalVariablesInit(void);
void TTPLPFC_calibrateOffset(volatile float32_t *ac_sensedOffset, float32_t k1, float32_t k2, uint32_t adc_result_base, ADC_SOCNumber soc_number);
void TTPLPFC_HAL_setPinsAsPWM(void);
void TTPLPFC_HAL_setupInterrupt(void);
void TTPLPFC_autoStart();
void computeNotchFltrCoeff(TTPLPFC_NOTCH_2P2Z *v, float32_t Fs, float32_t notch_freq, float32_t c1, float32_t c2);
void TTPLPFC_HAL_setupBoardProtection(uint32_t base1, uint32_t base3,
                                      float32_t current_limit,
                                      float32_t current_max_sense);

void TTPLPFC_HAL_setupCMPSS(uint32_t base1, float32_t current_limit, float32_t current_max_sense); 

#pragma CODE_SECTION(ISR1, ".TI.ramfunc");
__interrupt void ISR1(void);

#pragma CODE_SECTION(ISR2, ".TI.ramfunc");
__interrupt void ISR2(void);

#pragma FUNC_ALWAYS_INLINE(TTPLPFC_read_acReturnCurrent)
static inline void TTPLPFC_read_acReturnCurrent()
{
    uint16_t raw_current_soc1 = ADC_readResult(TTPLPFC_IL_ADCRESULTREGBASE, TTPLPFC_IL_ADC_SOC_NO_1); 
    uint16_t raw_current_soc2 = ADC_readResult(TTPLPFC_IL_ADCRESULTREGBASE, TTPLPFC_IL_ADC_SOC_NO_2); 

    float32_t avg_current_raw = (float32_t)(raw_current_soc1 + raw_current_soc2) * 0.5f;
    TTPLPFC_ac_cur_sensed_pu = -1.0f * (((avg_current_raw * TTPLPFC_ADC_PU_SCALE_FACTOR) - TTPLPFC_iLMeasOffset_pu) * 2.0f);
}

#pragma FUNC_ALWAYS_INLINE(TTPLPFC_read_acVoltage_separateResistor) // ith edit acording to our code
static inline void TTPLPFC_read_acVoltage_separateResistor()
{
    uint16_t raw_vac_L_soc1 = ADC_readResult(TTPLPFC_VACL_ADCRESULTREGBASE, TTPLPFC_VACL_ADC_SOC_NO_1);
    uint16_t raw_vac_L_soc2 = ADC_readResult(TTPLPFC_VACL_ADCRESULTREGBASE, TTPLPFC_VACL_ADC_SOC_NO_2);

    float32_t avg_vac_L_raw = (float32_t)(raw_vac_L_soc1 + raw_vac_L_soc2) * 0.5f;
    TTPLPFC_ac_L_sensed_pu = avg_vac_L_raw * TTPLPFC_ADC_PU_SCALE_FACTOR;
    // 4. HAL Hardware Normalization: Subtract bias and map range to [-1.0, +1.0]
    // This isolates the hardware change completely inside this function!
    // ADD THE -1.0f MULTIPLIER HERE TO INVERT THE GRID POLARITY if inductor is in neutral line
    TTPLPFC_ac_vol_sensed_pu = -1.0f * ((TTPLPFC_ac_L_sensed_pu - TTPLPFC_vACLMeasOffset_pu) * 2.0f);
}

static inline void TTPLPFC_read_busVoltage()
{
    // ------------------------------------------------------------------
    // STEP 1: Read the raw 12-bit ADC values for the DC Bus
    // (Oversampled twice using SOC1 and SOC2 for noise reduction)
    // ------------------------------------------------------------------
    uint16_t raw_vbus_soc1 = ADC_readResult(TTPLPFC_VBUS_ADCRESULTREGBASE, TTPLPFC_VBUS_ADC_SOC_NO_1);
    uint16_t raw_vbus_soc2 = ADC_readResult(TTPLPFC_VBUS_ADCRESULTREGBASE, TTPLPFC_VBUS_ADC_SOC_NO_2); 
    float32_t avg_vbus_raw = (float32_t)(raw_vbus_soc1 + raw_vbus_soc2) * 0.5f;
    TTPLPFC_vBus_sensed_pu = avg_vbus_raw * TTPLPFC_ADC_PU_SCALE_FACTOR;
}


#pragma FUNC_ALWAYS_INLINE(TTPLPFC_SPLL)
static inline void TTPLPFC_SPLL()
{
    SPLL_1PH_SOGI_run(&TTPLPFC_spll1, TTPLPFC_ac_vol_sensed_pu);
    TTPLPFC_spll_sine = TTPLPFC_spll1.sine;
    TTPLPFC_spll_cosine = TTPLPFC_spll1.cosine;

    if(fabsf(TTPLPFC_spll1.ylf[0]) > 2.0f)
    {
        if(TTPLPFC_ac_vol_sensed_pu > 0.0f)
        {
            TTPLPFC_ac_sign_filtered = 1;
        }
        else
        {
            TTPLPFC_ac_sign_filtered = 0;
        }
    }
    else
    {
        if(TTPLPFC_spll1.sine > 0.0f)
        {
            TTPLPFC_ac_sign_filtered = 1;
        }
        else
        {
            TTPLPFC_ac_sign_filtered = 0;
        }
    }

    TTPLPFC_acSine_Prev = TTPLPFC_acSine;
    TTPLPFC_acSine = TTPLPFC_spll_sine;

}

#pragma FUNC_ALWAYS_INLINE(TTPLPFC_runCurrentLoop)
static inline void TTPLPFC_runCurrentLoop()
{
    if(TTPLPFC_closeGiLoop == 1)
    {

        TTPLPFC_gi_out = GI_RUN((DCL_PI *)&TTPLPFC_gi,
                                TTPLPFC_ac_cur_sensed_pu,
                                TTPLPFC_ac_cur_ref_inst_pu);

        // float32_t ideal_ac_vol_pu = ( TTPLPFC_guiVrms_Volts * 1.4142135f) * TTPLPFC_spll_sine;


        TTPLPFC_dutyPU = ( TTPLPFC_gi_out + (TTPLPFC_ac_vol_sensed_pu *
                            (float32_t)TTPLPFC_VAC_MAX_SENSE_VOLT /
                            (float32_t)TTPLPFC_VDCBUS_MAX_SENSE_VOLT)
                            - TTPLPFC_inductor_voltage_drop_feedforward )
                            / (TTPLPFC_vBus_sensed_pu);

        // TTPLPFC_dutyPU = (TTPLPFC_dutyPU >
        // (float32_t)(1.0f))?(float32_t)(1.0f):TTPLPFC_dutyPU;
        // TTPLPFC_dutyPU = (TTPLPFC_dutyPU <
        // (float32_t)(-1.0f))?(float32_t)(-1.0f):TTPLPFC_dutyPU;
        if(TTPLPFC_dutyPU > 0.97f)
        {
            TTPLPFC_dutyPU = 0.97f;
        }
        else if(TTPLPFC_dutyPU < -0.97f)
        {
            TTPLPFC_dutyPU = -0.97f;
        }
    }
    else
    {
        TTPLPFC_dutyPU = 0.01f;
    }
}
static inline void TTPLPFC_HAL_updatePWM(uint32_t base3, float32_t duty, float32_t phase2ScaleFactor)
{
    uint32_t dutyPWMReg;

    // 1. Calculate the timer tick count for the desired duty cycle
    // We divide by 2.0f because the PWM is likely in Up-Down count mode
    dutyPWMReg = (uint32_t)((float32_t)(TTPLPFC_PFC_PWM_PERIOD / 2.0f) * fabsf(duty));

    // 2. Apply the phase scale factor
    uint16_t finalCompCount = (uint16_t)((float32_t)dutyPWMReg * phase2ScaleFactor);

    // 3. Write to the CMPA register using the standard DriverLib API
    EPWM_setCounterCompareValue(base3, EPWM_COUNTER_COMPARE_A, finalCompCount);
}


#pragma FUNC_ALWAYS_INLINE(TTPLPFC_pwmDriver)
static inline void TTPLPFC_pwmDriver()
{

    switch(TTPLPFC_pwm_SwState.enum_pwmSwState)
    {
        /*First state after B2 Tasks initialization*/
        case pwmSwState_normalOperation:
            //
            //Wait for positive zero crossing: pwmSwState_positiveZeroCrossing1
            //PWM state get into positive zero crossing state1 when Vin < 0.
            //TTPLPFC_threshold_PZC2=0.01,
            //
            if(TTPLPFC_acSine < TTPLPFC_threshold_PZC2 && TTPLPFC_acSine_Prev < 0)
            {
                //State switch
                TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_positiveZeroCrossing1;
                //Limit PU of duty.
                TTPLPFC_dutyPU = 0.004f;
                //
                //Force PWM output low by AQ(LOW_FREQ) and DB(HIGH_FREQ).
                //
                EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_SW_OUTPUT_LOW);
                EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_SW_OUTPUT_LOW);
                EPWM_setRisingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_PFC_PWM_PERIOD);
                EPWM_setFallingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_PFC_PWM_PERIOD);

                //Limit output of current loop PI regulator.
                //
                TTPLPFC_gi.i10 = 0;
                TTPLPFC_gi.i6 = 1;
                TTPLPFC_gi_out = 0;

                //Clear trip flags twice.
                //This flag has been cleared in B2 Tasks.
                EPWM_clearTripZoneFlag(TTPLPFC_LOW_FREQ_PWM_BASE, ( EPWM_TZ_INTERRUPT_OST | EPWM_TZ_INTERRUPT_CBC | EPWM_TZ_INTERRUPT_DCAEVT1 ) );
                EPWM_clearTripZoneFlag(TTPLPFC_HIGH_FREQ_PWM_BASE, ( EPWM_TZ_INTERRUPT_OST | EPWM_TZ_INTERRUPT_CBC | EPWM_TZ_INTERRUPT_DCAEVT1 ) );

                //Initialize current loop reference.
                TTPLPFC_ac_cur_ref_inst_pu = 0.00f;
                //Set close loop flags. Begin close loop actions.
                //
                TTPLPFC_closeGiLoop = 1;
                TTPLPFC_closeGvLoop = 1;
            }
            break;

        /*Positive half state*/
        case pwmSwState_positiveHalf:
            //
            //Set LOW_FREQ PWM output to control current direction.
            //Set DBRED to allow HIGH_FREQ PWM output.
            EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_SW_OUTPUT_LOW);
            EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_SW_OUTPUT_HIGH);
            EPWM_setRisingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_dbRED_SetValue_ticks);

            //TTPLPFC_threshold_NZC1=0.01,
            //when TTPLPFC_ac_sign_filtered == 0, Vin is negative.
            //
            if(TTPLPFC_acSine < TTPLPFC_threshold_NZC1 || TTPLPFC_ac_sign_filtered == 0)
                {
                //State switch.
                TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_negativeZeroCrossing1;
                //
                //AQCSFRC xA LOW, xB LOW         
                EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_SW_OUTPUT_LOW);
                EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_SW_OUTPUT_LOW);
                }
            break;
        /*NZC state1:*/
        case pwmSwState_negativeZeroCrossing1 :

            //TTPLPFC_stateSlew++;
            //Force high_freq PWM output low by DB(HIGH_FREQ).

            EPWM_setRisingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_PFC_PWM_PERIOD);
            EPWM_setFallingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_PFC_PWM_PERIOD);

            //Limit PU of duty.
            //
            TTPLPFC_dutyPU = 0.004f;
            if(TTPLPFC_acSine <= 0 )
            {
                //State switch.
                TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_negativeZeroCrossing2;
            }
            break;
        /*NZC state2:*/
        case pwmSwState_negativeZeroCrossing2 :

            //
            //TTPLPFC_stateSlew++;
            //Limit PU of duty.
            //
            TTPLPFC_dutyPU = 0.004f;
            if(TTPLPFC_acSine < TTPLPFC_threshold_NZC2)
            {
                //
                //Initialize two flags. Use in control DBFED in NZC3.
                //
                TTPLPFC_stateSlew = 0;
                TTPLPFC_softStartDuty_ticks = 0;
                //
                //State switch.
                TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_negativeZeroCrossing3;

                //Enable xA xB Swap
                // Swaps the outputs so that Channel A outputs DBB, and Channel B outputs DBA
                EPWM_setDeadBandOutputSwapMode(TTPLPFC_HIGH_FREQ_PWM_BASE, EPWM_DB_OUTPUT_A, true);
                EPWM_setDeadBandOutputSwapMode(TTPLPFC_HIGH_FREQ_PWM_BASE, EPWM_DB_OUTPUT_B, true);

                //PI parameter use in PZC3 state.
                TTPLPFC_gi.i10 = 0;
                TTPLPFC_gi.i6 = 1;
                TTPLPFC_gi.Ki = 0;
                TTPLPFC_gi_out = 0;
            }
            break;

        /*NZC state3:*/
        case pwmSwState_negativeZeroCrossing3 :

            //
            //Control DBFED.
            //
            TTPLPFC_softStartDuty_ticks = TTPLPFC_softStartDuty_ticks + 1;
            TTPLPFC_softStartDeadBandFED_ticks = TTPLPFC_PFC_PWM_PERIOD - TTPLPFC_softStartDuty_ticks * 50;

            //Limit DBFED.
            //TTPLPFC_dbFED_SetValue_ticks=10
            if(TTPLPFC_softStartDeadBandFED_ticks < TTPLPFC_dbFED_SetValue_ticks)
            {
                TTPLPFC_softStartDeadBandFED_ticks =
                        TTPLPFC_dbFED_SetValue_ticks;
            }
            //Set DBFED=500?.
            EPWM_setFallingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_softStartDeadBandFED_ticks);
            //Count work times in PZC3.
            //
            TTPLPFC_stateSlew++;
            if(TTPLPFC_stateSlew > TTPLPFC_stateSlewMax && TTPLPFC_ac_sign_filtered == 0)
            {
                //PI parameter use in PZC3 state.
                //
                TTPLPFC_gi.i10 = 0;
                TTPLPFC_gi.i6 = 1;
                TTPLPFC_gi.Ki = TTPLPFC_gi_pi_ki;
                TTPLPFC_gi.Umax = TTPLPFC_GI_PI_MAX;
                TTPLPFC_gi.Umin = TTPLPFC_GI_PI_MIN;
                TTPLPFC_gi_out = 0;
                //State switch.
                //
                TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_negativeHalf;

                //Set DBFED=10
                //
                EPWM_setFallingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_dbFED_SetValue_ticks);
                //Reset flags.
                //
                TTPLPFC_softStartDuty_ticks = 0;
                TTPLPFC_stateSlew = 0;
            }
            break;

        /*Negative half state*/
        case pwmSwState_negativeHalf:

            //
            //Set LOW_FREQ PWM output to control current direction.
            //Set DBRED to allow HIGH_FREQ PWM output.
            EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_SW_OUTPUT_HIGH);
            EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_SW_OUTPUT_LOW);
            EPWM_setRisingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_dbRED_SetValue_ticks);


            if( TTPLPFC_acSine > TTPLPFC_threshold_PZC1 || TTPLPFC_ac_sign_filtered == 1)
            {
                //State switch.
                TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_positiveZeroCrossing1;
                //AQCSFRC xA LOW, xB LOW
                EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_SW_OUTPUT_LOW);
                EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_SW_OUTPUT_LOW);
            }
            break;

        /*PZC state1:*/
        case pwmSwState_positiveZeroCrossing1 :

            //TTPLPFC_stateSlew++; //DONOTUSE
            //Force high_freq PWM output low by DB(HIGH_FREQ).
            EPWM_setRisingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_PFC_PWM_PERIOD);
            EPWM_setFallingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_PFC_PWM_PERIOD);

            //Limit PU of duty.
            //
            TTPLPFC_dutyPU = 0.004f;
            if(TTPLPFC_acSine >= 0 )
            {
                //State switch.
                TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_positiveZeroCrossing2;
            }
            break;

        /*PZC state2:*/
        case pwmSwState_positiveZeroCrossing2 :

            //TTPLPFC_stateSlew++;//DONOTUSE
            //Limit PU of duty.
            TTPLPFC_dutyPU = 0.004f;
            if(TTPLPFC_acSine > TTPLPFC_threshold_PZC2 )
            {
                //State switch.
                //
                TTPLPFC_pwm_SwState.enum_pwmSwState =
                        pwmSwState_positiveZeroCrossing3;

                //Initialize two flags. Use in control DBFED in PZC3.
                TTPLPFC_stateSlew = 0;
                TTPLPFC_softStartDuty_ticks = 0;

                //Dead band output swap disabled.
    // Restores normal routing (Channel A outputs DBA, Channel B outputs DBB)
    EPWM_setDeadBandOutputSwapMode(TTPLPFC_HIGH_FREQ_PWM_BASE, EPWM_DB_OUTPUT_A, false);
    EPWM_setDeadBandOutputSwapMode(TTPLPFC_HIGH_FREQ_PWM_BASE, EPWM_DB_OUTPUT_B, false);

                //PI parameter use in PZC3 state
                TTPLPFC_gi.i10 = 0;
                TTPLPFC_gi.i6 = 1;
                TTPLPFC_gi_out = 0;
                TTPLPFC_gi.Ki = 0;
            }
            break;

        /*PZC state3:*/
        case pwmSwState_positiveZeroCrossing3 :

            //Control DBFED.
            // TTPLPFC_PFC_PWM_PERIOD = 1000
            TTPLPFC_softStartDuty_ticks = TTPLPFC_softStartDuty_ticks + 1;
            TTPLPFC_softStartDeadBandFED_ticks = TTPLPFC_PFC_PWM_PERIOD - TTPLPFC_softStartDuty_ticks * 50;
            //
            //Limit DBFED.
            if(TTPLPFC_softStartDeadBandFED_ticks < TTPLPFC_dbFED_SetValue_ticks )
            {
                TTPLPFC_softStartDeadBandFED_ticks = TTPLPFC_dbFED_SetValue_ticks;
            }
            //Set DBFED=500?.
            EPWM_setFallingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_softStartDeadBandFED_ticks);
            //Count work times in PZC3.
            TTPLPFC_stateSlew++;
            if(TTPLPFC_stateSlew > TTPLPFC_stateSlewMax && TTPLPFC_ac_sign_filtered == 1)
            {
                //PI parameters use in positive half.
                TTPLPFC_gi.i10 = 0;
                TTPLPFC_gi.i6 = 1;
                TTPLPFC_gi_out = 0;
                TTPLPFC_gi.Ki = TTPLPFC_gi_pi_ki;
                //State switch.
                TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_positiveHalf;
                //Set DBFED=10
                EPWM_setFallingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_dbFED_SetValue_ticks);
                //Reset flags.
                TTPLPFC_stateSlew = 0;
                TTPLPFC_softStartDuty_ticks = 0;
            }
            break;
        /*Protect state: OCP OVP*/
        case pwmSwState_defaultState:

            //Limit PU of duty.
            TTPLPFC_dutyPU = 0.01f;
            //Force PWM output low by AQ(LOW_FREQ) and DB(HIGH_FREQ).
            EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_SW_OUTPUT_LOW);
            EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_SW_OUTPUT_LOW);
            EPWM_setRisingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_PFC_PWM_PERIOD);
            EPWM_setFallingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_PFC_PWM_PERIOD);
            
            break;
        default:
            TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_defaultState;
    }

}

#pragma FUNC_ALWAYS_INLINE(TTPLPFC_acCurrentRef)
static inline void TTPLPFC_acCurrentRef()
{
    // ========================================================================
    // STEP 1: Calculate Instantaneous Current Reference
    // Modulates the DC amplitude from the voltage loop with the AC grid sine wave.
    // Includes a cosine term for input capacitor leading current compensation.
    // ========================================================================
    if(TTPLPFC_closeGiLoop == 1)
    {
        TTPLPFC_ac_cur_ref_inst_pu = ( TTPLPFC_ac_cur_ref_pu * TTPLPFC_spll_sine ) + ( TTPLPFC_thetaOffset_pu * TTPLPFC_spll_cosine ) ;
    }

    // ========================================================================
    // STEP 2: Calculate Inductor Voltage Drop Feed-Forward (di/dt)
    // Formula: V_L = L * (di/dt)
    // Scaled from Amps/Volts into the Per-Unit (PU) system.
    // ========================================================================
    
    // 1. Calculate the change in current reference (delta I)
    TTPLPFC_inductor_voltage_drop_feedforward = -(float32_t)1.0 *
                                (TTPLPFC_ac_cur_ref_inst_pu -
                                TTPLPFC_ac_cur_ref_inst_prev_pu) *
                                ((float32_t)TTPLPFC_PFC_INDUCTOR_VALUE *
                                TTPLPFC_CONTROL_ISR_FREQUENCY *
                                TTPLPFC_IL_MAX_SENSE_AMPS /
                                TTPLPFC_VDCBUS_MAX_SENSE_VOLT);

    TTPLPFC_ac_cur_ref_inst_prev_pu = TTPLPFC_ac_cur_ref_inst_pu;
}

#pragma FUNC_ALWAYS_INLINE(TTPLPFC_runVoltageLoop)
static inline void TTPLPFC_runVoltageLoop()
{
    if(TTPLPFC_closeGvLoop == 1)
    {
        if(fabsf(TTPLPFC_vBusRef_pu - TTPLPFC_vBusRefSlewed_pu) > 0.0001f)
        {
            if(TTPLPFC_vBusRef_pu > TTPLPFC_vBusRefSlewed_pu)
            {
                TTPLPFC_vBusRefSlewed_pu = TTPLPFC_vBusRefSlewed_pu + 0.0001f;
            }
            else
            {
                TTPLPFC_vBusRefSlewed_pu = TTPLPFC_vBusRefSlewed_pu - 0.0001f;
            }
        }
        else
        {
            TTPLPFC_vBusRefSlewed_pu = TTPLPFC_vBusRef_pu;
        }
        TTPLPFC_nonLinearVoltageLoopFlag = 0;
    }

    if(TTPLPFC_closeGvLoop == 1)
    {
        if(TTPLPFC_firstTimeGvLoop == 1)
        {
            TTPLPFC_vBusRefSlewed_pu = TTPLPFC_vBus_sensed_pu;
            TTPLPFC_firstTimeGvLoop = 0;
        }

        TTPLPFC_vBusError_pu = fabsf(TTPLPFC_vBusRefSlewed_pu
                                     - TTPLPFC_vBus_sensedFiltered_notch2);

        if(TTPLPFC_nonLinearVoltageLoopFlag == 0)
        {
            TTPLPFC_gv.Kp = TTPLPFC_GV_PI_KP;
            TTPLPFC_gv.Ki = TTPLPFC_GV_PI_KI;
        }
        else
        {
            if(TTPLPFC_vBusError_pu > 0.005f)
            {
                if(TTPLPFC_gv.Kp < (
                        TTPLPFC_NON_LINEAR_V_LOOP_KP_MULTIPLIER
                        * TTPLPFC_GV_PI_KP))
                {
                    TTPLPFC_gv.Kp = TTPLPFC_gv.Kp + 0.05f;
                }
            }
            else if(TTPLPFC_vBusError_pu < 0.001f)
            {
                if(TTPLPFC_gv.Kp > TTPLPFC_GV_PI_KP)
                {
                    TTPLPFC_gv.Kp = TTPLPFC_gv.Kp - 0.05f;
                }
            }
        }
         
        TTPLPFC_gv_out = GV_RUN((DCL_PI *)&TTPLPFC_gv, TTPLPFC_vBusRefSlewed_pu,
                                TTPLPFC_vBus_sensedFiltered_notch2);


        TTPLPFC_ac_cur_ref_pu = TTPLPFC_gv_out * TTPLPFC_vBusAvg_pu / (TTPLPFC_guiVrms_Volts_pu);
        // TTPLPFC_ac_cur_ref_pu = 0.02 ;
    }
}

#pragma FUNC_ALWAYS_INLINE(TTPLPFC_overVoltageProtection)
static inline void  TTPLPFC_overVoltageProtection()
{
    if(TTPLPFC_guiVbus_Volts > TTPLPFC_guiVbusMax_Volts || TTPLPFC_guiVrms_Volts > 255.5f)
    {
        TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_defaultState;

        EPWM_forceTripZoneEvent(TTPLPFC_HIGH_FREQ_PWM_BASE, EPWM_TZ_FORCE_EVENT_OST);
        EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE,
                                                EPWM_AQ_OUTPUT_A ,
                                                EPWM_AQ_SW_OUTPUT_LOW);
        EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE,
                                                EPWM_AQ_OUTPUT_B ,
                                                EPWM_AQ_SW_OUTPUT_LOW);
                                                
        TTPLPFC_board_Status.enum_boardStatus = boardStatus_OverVoltageTrip;
    }
}

#pragma FUNC_ALWAYS_INLINE(TTPLPFC_underVoltageProtection)
static inline void TTPLPFC_underVoltageProtection()
{
     if(TTPLPFC_guiVrms_Volts < 75.0f)
        {
            TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_defaultState;
            EPWM_forceTripZoneEvent(TTPLPFC_HIGH_FREQ_PWM_BASE, EPWM_TZ_FORCE_EVENT_OST);
            EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE,  EPWM_AQ_OUTPUT_A , EPWM_AQ_SW_OUTPUT_LOW);
            EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_B , EPWM_AQ_SW_OUTPUT_LOW);
            TTPLPFC_board_Status.enum_boardStatus =
                    boardStatus_InputUnderVoltageTrip;
        }
}

#pragma FUNC_ALWAYS_INLINE(TTPLPFC_overCurrentProtection)
static inline void TTPLPFC_overCurrentProtection()
{
    if((EPWM_getTripZoneFlagStatus(TTPLPFC_LOW_FREQ_PWM_BASE) & EPWM_TZ_INTERRUPT_DCAEVT1) != 0)
    {
        TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_defaultState;
        TTPLPFC_board_Status.enum_boardStatus = boardStatus_OverCurrentTrip;
    }
}


#endif
