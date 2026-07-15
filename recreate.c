#include "recreate.h"

volatile TTPLPFC_GI TTPLPFC_gi;
volatile TTPLPFC_GV TTPLPFC_gv;

//
//SPLL
//
SPLL_1PH_SOGI TTPLPFC_spll1;
TTPLPFC_NOTCH_2P2Z TTPLPFC_notch1, TTPLPFC_notch2;

// Variables for Group 1 (ISR2, Notch Filters, PI Controllers)
uint16_t RamfuncsLoadStart;
uint16_t RamfuncsLoadSize;
uint16_t RamfuncsRunStart;


//
// Display Values
//
volatile float32_t TTPLPFC_guiVbus_Volts;
float32_t TTPLPFC_guiVbusMax_Volts;
volatile float32_t TTPLPFC_guiVrms_Volts;
volatile float32_t TTPLPFC_guiVrms_Volts_pu;
float32_t TTPLPFC_guiACFreq_Hz;
float32_t TTPLPFC_guiPrms_W;
float32_t TTPLPFC_guiIrms_Amps;
float32_t TTPLPFC_guiVavg_Volts;
float32_t TTPLPFC_guiFreqAvg_Hz;
float32_t TTPLPFC_guiVema_Volts;
float32_t TTPLPFC_ac_volRmsEma_sensed_Volts;
float32_t TTPLPFC_guiVin_Volts;
// 10 corresponds to 100ns dead time
//
uint32_t TTPLPFC_dbRED_SetValue_ticks;
uint32_t TTPLPFC_dbRED_SetValue_Temp_ticks;
volatile uint32_t TTPLPFC_dbFED_SetValue_ticks;
uint32_t TTPLPFC_dbRED_Min_ticks;
uint32_t TTPLPFC_dbRED_Max_ticks;

//
// AC Current Measurement
//
volatile float32_t TTPLPFC_ac_cur_sensed_pu, TTPLPFC_iLVrefMeas_pu;
volatile float32_t TTPLPFC_ac_cur_ref_pu;
float32_t TTPLPFC_iLMeasScaled_Amps;
float32_t TTPLPFC_iLMeasOffset_pu;
float32_t TTPLPFC_ac_cur_ref_inst_pu, TTPLPFC_ac_cur_ref_inst_prev_pu;
//
//Output Voltage measurement
//
volatile float32_t TTPLPFC_vBus_sensed_pu;
float32_t TTPLPFC_vBusMeasOffset_pu;
float32_t TTPLPFC_vBusRef_pu;
float32_t TTPLPFC_vBus_sensedFiltered_notch1;
float32_t TTPLPFC_vBus_sensedFiltered_notch2;
//
//Input voltage measurement
//
volatile float32_t TTPLPFC_ac_L_sensed_pu;
volatile float32_t TTPLPFC_ac_N_sensed_pu, TTPLPFC_ac_vol_sensed_pu;
float32_t TTPLPFC_vACLMeasOffset_pu;
float32_t TTPLPFC_vACNMeasOffset_pu, TTPLPFC_vACMeasOffset_pu;

//
//Duty relation.
//
volatile float32_t TTPLPFC_dutyPU, TTPLPFC_dutyPU_DC;
volatile float32_t TTPLPFC_thetaOffset_pu;

//
//Control flags.
//
int32_t TTPLPFC_closeGiLoop, TTPLPFC_closeGvLoop;
volatile int32_t TTPLPFC_relayConnect;
int32_t TTPLPFC_autoStartSlew, TTPLPFC_firstTimeGvLoop;
// Flags for detecting ZCD
volatile float32_t TTPLPFC_acSine;
float32_t TTPLPFC_acSine_Prev;
float32_t TTPLPFC_threshold_PZC1, TTPLPFC_threshold_PZC2;
float32_t TTPLPFC_threshold_NZC1, TTPLPFC_threshold_NZC2;

//
// 1 if using non linear voltage loop, 0 otherwise
//
uint32_t TTPLPFC_nonLinearVoltageLoopFlag;

//
//Filtered DC&AC voltage measurement
//
float32_t TTPLPFC_vBusAvg_pu;
float32_t TTPLPFC_vACRmsMeasAvg_pu;

//
//inductor_voltage_drop_feedforward
//
float32_t TTPLPFC_inductor_voltage_drop_feedforward;
//volage set point
float32_t TTPLPFC_vBusRefSlewed_pu;
//Other display Values
float32_t TTPLPFC_guiIL_Amps;
float32_t TTPLPFC_guiPowerFactor;
float32_t TTPLPFC_guiVA_VA;
//Softstart in pwmSwState switch
float32_t TTPLPFC_softStartDuty_ticks;
int32_t TTPLPFC_stateSlew = 0;
int32_t TTPLPFC_stateSlewMax;
volatile uint32_t TTPLPFC_softStartDeadBandFED_ticks;
//Controller output.
volatile float32_t TTPLPFC_gi_out;
float32_t TTPLPFC_gv_out, TTPLPFC_gi_pi_ki;
//Status flags.
// TTPLPFC_Lab_EnumType TTPLPFC_lab;
TTPLPFC_boardState TTPLPFC_board_State;
TTPLPFC_boardStatus TTPLPFC_board_Status;
TTPLPFC_pwmSwState TTPLPFC_pwm_SwState;
//Filter BUS voltage sensed result.
volatile float32_t TTPLPFC_vBusMeasBuff_pu[10];
float32_t TTPLPFC_vBusMeasFiltered_pu;
int32_t TTPLPFC_vBusMeasBuffIndex = 0;
//SPLL result. Vin direction.
//
float32_t TTPLPFC_spll_sine, TTPLPFC_spll_cosine;
int32_t TTPLPFC_ac_sign_filtered;
// Globals, these are not config parameters, user are not required to edit them
uint16_t TTPLPFC_txEventSts, TTPLPFC_rxEventSts;
//Voltage loop flag.
float32_t TTPLPFC_vBusError_pu;
float32_t TTPLPFC_phase2ScaleFactor;

//Relay control
uint16_t TTPLPFC_relay_count;
// Variables used to calibrate measurement offsets
// Offset filter coefficient K1: 0.05/(T+0.05);
//
float32_t TTPLPFC_k1;

//Offset filter coefficient K2: T/(T+0.05)
//
float32_t TTPLPFC_k2;
int16_t i;
volatile int16_t TTPLPFC_initializationFlag;
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


// // // ADC timer_isr variables
volatile float32_t temp_sum_squares_ac_pu = 0.0f;    // Changed to float to avoid casting in ISR
volatile float32_t sum_squares_ac_pu = 0.0f;      // Changed to float
volatile uint16_t sample_counter = 0;
volatile bool data_ready_flag = false;




////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



//---  State Machine Related ---
//
int16_t vTimer0[4];         // Virtual Timers slaved off CPU Timer 0 (A events)
int16_t vTimer1[4];         // Virtual Timers slaved off CPU Timer 1 (B events)

//
// Variable declarations for state machine
//
void (*Alpha_State_Ptr)(void);  // Base States pointer
void (*A_Task_Ptr)(void);       // State pointer A branch
void (*B_Task_Ptr)(void);       // State pointer B branch

//
// State Machine function prototypes
//
void A0(void);  //state A0
void B0(void);  //state B0
//
// A branch states
//
void A1(void);  //state A1
//
// B branch states
//
void B1(void);  //state B1
void B2(void);  //state B2
void B3(void);  //state B3
//
// --- MAIN ---
//
void main(void)
{
    //
    // Initialize device clock and peripherals
    //
    Device_init();

    #ifdef _FLASH
    // ONE copy moves ISR1, ISR2, and all DCL math into 0-wait-state Local RAM!
    memcpy(&RamfuncsRunStart, &RamfuncsLoadStart, (size_t)&RamfuncsLoadSize);
    #endif
    //
    // Disable pin locks and enable internal pull-ups.
    //
    Device_initGPIO();

    //
    // Initialize PIE and clear PIE registers. Disables CPU interrupts.
    //
    Interrupt_initModule();

    //
    // Initialize the PIE vector table with pointers to the shell Interrupt
    // Service Routines (ISR).
    //
    Interrupt_initVectorTable();
    cputimer_init();
    Board_init();
    C2000Ware_libraries_init();

    Alpha_State_Ptr = &A0;
    A_Task_Ptr = &A1;
    B_Task_Ptr = &B1;

    //
    // --- Initialize
    //
    SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);
    TTPLPFC_HAL_setupPWM(TTPLPFC_LOW_FREQ_PWM_BASE, TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_PFC_PWM_PERIOD, TTPLPFC_HIGH_FREQ_PWM_DEADBAND_RED_COUNT, TTPLPFC_HIGH_FREQ_PWM_DEADBAND_FED_COUNT);
    TTPLPFC_setupADC();
    TTPLPFC_setupProfilingGPIO();
    TTPLPFC_setupRelayGPIO();
    TTPLPFC_globalVariablesInit();
    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);
    TTPLPFC_HAL_setupTrigForADC(TTPLPFC_HIGH_FREQ_PWM_BASE);

    TTPLPFC_calibrateOffset(&TTPLPFC_iLMeasOffset_pu, TTPLPFC_k1, TTPLPFC_k2, TTPLPFC_IL_ADCRESULTREGBASE, TTPLPFC_IL_ADC_SOC_NO_1);

    // 2. Calibrate the AC Grid L-Line Voltage Sense (0V = ~1.65V)
    TTPLPFC_calibrateOffset(&TTPLPFC_vACLMeasOffset_pu, TTPLPFC_k1, TTPLPFC_k2, TTPLPFC_VACL_ADCRESULTREGBASE, TTPLPFC_VACL_ADC_SOC_NO_1);

    //
    // note the value below is determined by looking at the DC component
    //
    // TTPLPFC_iLMeasOffset_pu = 0.50f; //5
    // TTPLPFC_vACLMeasOffset_pu = 0.50f; //2

    TTPLPFC_HAL_setupBoardProtection(TTPLPFC_LOW_FREQ_PWM_BASE, TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_IL_TRIP_LIMIT_AMPS, TTPLPFC_IL_MAX_SENSE_AMPS); // board protection will do at the end
    TTPLPFC_HAL_setPinsAsPWM();
    TTPLPFC_HAL_setupInterrupt();

    EALLOW;
    //
    //Enable Global interrupt INTM.
    //Enable Global realtime interrupt DBGM
    //
    EINT;
    ERTM;
    EDIS;
    while(1)
    {   

        (*Alpha_State_Ptr)();   // jump to an Alpha state (A0,B0,...)
        if(TTPLPFC_initializationFlag == 1)
        {
            TTPLPFC_initializationFlag = 0;
        }
       
    }
}

    
    // 
    
    // Voltage Loop PI Controller goes here...


// FAST LOOP: 50kHz (Triggered by EPWM6 SOCA prescaled by 1)
__interrupt void ISR1(void)
{
    #pragma diag_suppress = 770
    #pragma diag_suppress = 173
    HWREG(GPIODATA_BASE + GPIO_O_GPASET) = TTPLPFC_GPIO_PROFILING1_SET;
    #pragma diag_warning = 770
    #pragma diag_warning = 173

    TTPLPFC_read_acReturnCurrent(); 
    TTPLPFC_read_acVoltage_separateResistor();
    // Update global normalized voltage
    TTPLPFC_SPLL();
    TTPLPFC_runCurrentLoop();
    TTPLPFC_pwmDriver(); 
    // TTPLPFC_dutyPU = 0.5f ;
    TTPLPFC_HAL_updatePWM(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_dutyPU, TTPLPFC_phase2ScaleFactor);//here you are
    
    //starting of close loop feed forward term
    // float peak_grid_vol = TTPLPFC_guiVrms_Volts * 1.4142f; 
    // float abs_v_ac_inst = fabsf(peak_grid_vol * TTPLPFC_spll1.sine);
    // float theta = TTPLPFC_spll1.theta; // 0 to 2*PI
    // bool in_blanking_window = (theta < BLANKING_ANGLE_RAD) || 
    //                           (theta > (PI_VAL - BLANKING_ANGLE_RAD) && theta < (PI_VAL + BLANKING_ANGLE_RAD)) ||
    //                           (theta > (TWO_PI_VAL - BLANKING_ANGLE_RAD));


    TTPLPFC_dbRED_SetValue_ticks = TTPLPFC_HIGH_FREQ_PWM_DEADBAND_RED_COUNT;//10
    
    TTPLPFC_acCurrentRef();

    TTPLPFC_read_busVoltage();

    TTPLPFC_vBusMeasBuff_pu[TTPLPFC_vBusMeasBuffIndex] = TTPLPFC_vBus_sensed_pu;
    TTPLPFC_vBusMeasBuffIndex++;
    
    if(TTPLPFC_vBusMeasBuffIndex >= 5)
    {
        TTPLPFC_vBusMeasBuffIndex = 0;
    }

    // RMS Accumulation
    temp_sum_squares_ac_pu += (TTPLPFC_ac_vol_sensed_pu * TTPLPFC_ac_vol_sensed_pu);
    sample_counter++;
    if(sample_counter >= 1000)
    {
        sum_squares_ac_pu = temp_sum_squares_ac_pu; 
        temp_sum_squares_ac_pu = 0.0f; 
        sample_counter = 0;
        data_ready_flag = true;
    }


    EPWM_clearEventTriggerInterruptFlag(EPWM1_BASE);
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP3);

    #pragma diag_suppress = 770
    #pragma diag_suppress = 173
    HWREG(GPIODATA_BASE  + GPIO_O_GPACLEAR) = TTPLPFC_GPIO_PROFILING1_CLEAR;
    #pragma diag_warning = 770
    #pragma diag_warning = 173
}
__interrupt void ISR2(void)
{
    #pragma diag_suppress = 770
    #pragma diag_suppress = 173
    HWREG(GPIODATA_BASE + GPIO_O_GPASET) = TTPLPFC_GPIO_PROFILING2_SET;
    #pragma diag_warning = 770
    #pragma diag_warning = 173

        int32_t vBusSensedBuffIndex1 = 0;
        EINT;
    //Filter the BUS voltage sensed result.
    //
    TTPLPFC_vBusMeasFiltered_pu = 0;
    for(vBusSensedBuffIndex1 = 0; vBusSensedBuffIndex1 < 5; vBusSensedBuffIndex1++)
    {
        TTPLPFC_vBusMeasFiltered_pu += TTPLPFC_vBusMeasBuff_pu[vBusSensedBuffIndex1];
    }
    TTPLPFC_vBusMeasFiltered_pu = TTPLPFC_vBusMeasFiltered_pu * 0.2f;
    TTPLPFC_vBus_sensedFiltered_notch1 = NOTCH_2P2Z_RUN(&TTPLPFC_notch1, TTPLPFC_vBusMeasFiltered_pu);
    TTPLPFC_vBus_sensedFiltered_notch2 = NOTCH_2P2Z_RUN(&TTPLPFC_notch2, TTPLPFC_vBus_sensedFiltered_notch1);

    TTPLPFC_runVoltageLoop();
    //the Exponential Moving Average (EMA). It is also known as a First-Order IIR (Infinite Impulse Response) Low-Pass Filter
    EMAVG_MACRO(TTPLPFC_vBus_sensedFiltered_notch2,
                TTPLPFC_vBusAvg_pu, (float32_t)0.001056); //previous value is (float32_t)0.000528 equation alpha = (2*pi*Fc)/Fsw
    EMAVG_MACRO((fabsf(TTPLPFC_ac_vol_sensed_pu) * TTPLPFC_VAC_MAX_SENSE_VOLT),
                TTPLPFC_ac_volRmsEma_sensed_Volts, (float32_t)0.0001); //previous value (float32_t)0.00005); 

    // TTPLPFC_rlyConnectFlag();
    //
    //GUI variables calculation and protect process.
    //
   if(data_ready_flag)
    {
        data_ready_flag = false;
        // Calculate RMS
       // Using the double-underscore intrinsic forces the TMU hardware instruction!
        TTPLPFC_guiVrms_Volts_pu = __sqrt(sum_squares_ac_pu * 0.001f) ;
        TTPLPFC_guiVrms_Volts =TTPLPFC_guiVrms_Volts_pu * TTPLPFC_VAC_MAX_SENSE_VOLT;
    }

    TTPLPFC_guiVbus_Volts = TTPLPFC_vBus_sensedFiltered_notch2 * TTPLPFC_VDCBUS_MAX_SENSE_VOLT;
    TTPLPFC_guiVin_Volts = (TTPLPFC_ac_vol_sensed_pu) * TTPLPFC_VAC_MAX_SENSE_VOLT;
    TTPLPFC_guiIL_Amps = TTPLPFC_ac_cur_sensed_pu * TTPLPFC_IL_MAX_SENSE_AMPS;

    TTPLPFC_overVoltageProtection();
    TTPLPFC_underVoltageProtection();
    TTPLPFC_overCurrentProtection();
    // TTPLPFC_rlyOnOff();
    
    #pragma diag_suppress = 770
    #pragma diag_suppress = 173
    HWREG(GPIODATA_BASE  + GPIO_O_GPACLEAR) = TTPLPFC_GPIO_PROFILING2_CLEAR;
    #pragma diag_warning = 770
    #pragma diag_warning = 173
}

void TTPLPFC_globalVariablesInit(void)
{
    

    //
    // --- SPLL ---
    //
    SPLL_1PH_SOGI_reset(&TTPLPFC_spll1);
    SPLL_1PH_SOGI_config(&TTPLPFC_spll1, GRID_FREQ, TTPLPFC_CONTROL_ISR_FREQUENCY, 222.2862f, -222.034f);
    SPLL_1PH_SOGI_coeff_calc(&TTPLPFC_spll1);

    /*PI parameter for current and voltage loop*/
    TTPLPFC_gi.Kp = TTPLPFC_GI_PI_KP;
    TTPLPFC_gi.Ki = TTPLPFC_GI_PI_KI;
    TTPLPFC_gi.Umax = TTPLPFC_GI_PI_MAX;
    TTPLPFC_gi.Umin = TTPLPFC_GI_PI_MIN;
    TTPLPFC_gi.i10 = 0;
    TTPLPFC_gi.i6 = 0;
    TTPLPFC_gi_pi_ki = TTPLPFC_GI_PI_KI;

    TTPLPFC_gv.Ki = TTPLPFC_GV_PI_KI;
    TTPLPFC_gv.Kp = TTPLPFC_GV_PI_KP;
    TTPLPFC_gv.Umax = TTPLPFC_GV_PI_MAX;
    TTPLPFC_gv.Umin = TTPLPFC_GV_PI_MIN;
    TTPLPFC_gv.i10 = 0;
    TTPLPFC_gv.i6 = 0;

    TTPLPFC_notch1.x1 = 0;
    TTPLPFC_notch1.x2 = 0;
    TTPLPFC_notch2.x1 = 0;
    TTPLPFC_notch2.x2 = 0;

    computeNotchFltrCoeff(&TTPLPFC_notch1,
                          (float32_t)(TTPLPFC_INSTRUMENTATION_ISR_FREQUENCY),
                          (float32_t)(GRID_FREQ * 2.0f), 
                          0.25f, 0.00001f);
                          
    computeNotchFltrCoeff(&TTPLPFC_notch2,
                          (float32_t)(TTPLPFC_INSTRUMENTATION_ISR_FREQUENCY),
                          (float32_t)(GRID_FREQ * 2.0f), 
                          0.25f, 0.00001f);

    TTPLPFC_notch1.x1 = 0;
    TTPLPFC_notch1.x2 = 0;
    TTPLPFC_notch2.x1 = 0;
    TTPLPFC_notch2.x2 = 0;


    /*Gui Variables initialize*/
    TTPLPFC_guiVbus_Volts = 0;
    TTPLPFC_guiACFreq_Hz = 0;
    TTPLPFC_guiPrms_W = 0;
    TTPLPFC_guiIrms_Amps = 0;
    TTPLPFC_guiVrms_Volts = 0;
    TTPLPFC_guiVavg_Volts = 0;
    TTPLPFC_guiFreqAvg_Hz = 0;
    TTPLPFC_guiVema_Volts = 0;
    TTPLPFC_guiVbusMax_Volts = 430;
    TTPLPFC_ac_volRmsEma_sensed_Volts = 0;
    TTPLPFC_guiVin_Volts = 0;


    /*A.D.T Variables: Dead band RED and FED set*/
    TTPLPFC_dbFED_SetValue_ticks = TTPLPFC_HIGH_FREQ_PWM_DEADBAND_FED_COUNT;
    TTPLPFC_dbRED_SetValue_ticks = TTPLPFC_HIGH_FREQ_PWM_DEADBAND_RED_COUNT;
    TTPLPFC_dbRED_SetValue_Temp_ticks =
    TTPLPFC_HIGH_FREQ_PWM_DEADBAND_RED_COUNT;
    TTPLPFC_dbRED_Min_ticks = TTPLPFC_HIGH_FREQ_PWM_DEADBAND_RED_MIN_COUNT;
    TTPLPFC_dbRED_Max_ticks = TTPLPFC_HIGH_FREQ_PWM_DEADBAND_RED_MAX_COUNT;


    /*Sample and loop variable initialization*/

    //
    //PU of inductor current sensed value.(-0.5~0.5). Used in control.
    //DC bias voltage (1.65V) in current sensed loop.
    //ADC result when inductor current=0. Use
    //TTPLPFC_calibrateOffset() to calculate.
    //
    TTPLPFC_ac_cur_sensed_pu = 0;
    TTPLPFC_iLVrefMeas_pu = 0;
    TTPLPFC_iLMeasOffset_pu = 0;

    //
    //PU of voltage sensed value.(0-1). Used in control.
    //ADC result when BUS voltage=0. Do not use now.
    //Reference for TTPLPFC_vBusRefSlewed_pu.
    //Result of vBus after use one notch filter.
    //Result of vBus after use two notch filter.
    //
    TTPLPFC_vBus_sensed_pu = 0;
    TTPLPFC_vBusMeasOffset_pu = 0;
    TTPLPFC_vBusRef_pu =
            TTPLPFC_VBUS_TYPICAL_VOLT / TTPLPFC_VDCBUS_MAX_SENSE_VOLT;
    TTPLPFC_vBus_sensedFiltered_notch1 = 0;
    TTPLPFC_vBus_sensedFiltered_notch2 = 0;

    //
    //Voltage loop PI output for current reference
    //(do not contain phase of Vin).
    //
    TTPLPFC_ac_cur_ref_pu = 0.03f;

    /*Input voltage measurement*/

    //
    //PU of Vin L line voltage sensed value.(0~1).
    //ADC result when Vin=0. Do not use now.
    //PU of Vin N line voltage sensed value.(0~1).
    //ADC result when Vin=0. Do not use now.
    // Do not use now.
    //
    TTPLPFC_ac_L_sensed_pu = 0;
    TTPLPFC_vACLMeasOffset_pu = 0;
    TTPLPFC_ac_N_sensed_pu = 0;
    TTPLPFC_vACNMeasOffset_pu = 0;
    TTPLPFC_vACMeasOffset_pu = 0;

    TTPLPFC_dutyPU = 0;               //PU of duty for ePWM module.
    TTPLPFC_dutyPU_DC = 0;            //PU of duty for TTPLPFC_DC_CHECK=1.
    TTPLPFC_dutyPU_DC = 0.5f;

    TTPLPFC_thetaOffset_pu = 0;          //Current loop reference adjust.
    /*Flags in ISR and idle loop tasks*/
    TTPLPFC_closeGiLoop = 0;          //Flag for close current control loop.
    TTPLPFC_closeGvLoop = 0;          //Flag for voltage current control loop.

    //
    //Flag for control relay.
    //First time enter voltage loop flag.
    //TTPLPFC_acSine=TTPLPFC_spll_sine=TTPLPFC_spll1.sine.
    //Record last period phase of Vin.
    //Start steps in B2 tasks.
    //Flag for change PI for voltage loop.
    //
    TTPLPFC_relayConnect = 0;
    TTPLPFC_firstTimeGvLoop = 1;
    TTPLPFC_acSine = 0;
    TTPLPFC_acSine_Prev = 0;
    TTPLPFC_autoStartSlew = 0;
    TTPLPFC_nonLinearVoltageLoopFlag = 0;

    /*Acsine threshold to switch pwmSwState*/
    TTPLPFC_threshold_PZC1 = PWM_SWITCHING_PZC1;
    TTPLPFC_threshold_PZC2 = PWM_SWITCHING_PZC2;
    TTPLPFC_threshold_NZC1 = PWM_SWITCHING_NZC1;
    TTPLPFC_threshold_NZC2 = PWM_SWITCHING_NZC2;

    /*Results after use digital LPF for vRms and vBus. Use in control loop*/
    TTPLPFC_vACRmsMeasAvg_pu = 0;
    TTPLPFC_vBusAvg_pu = 0;


    TTPLPFC_txEventSts = 0;
    TTPLPFC_rxEventSts = 0;



    /*pwmSwState*/
    TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_defaultState;
    TTPLPFC_stateSlewMax = 10;

    /*Relay control*/
    TTPLPFC_relay_count = 0;
    /*Calibrate measurement offsets*/
    TTPLPFC_k1 = 0.998f;
    TTPLPFC_k2 = 0.001999f;
    TTPLPFC_phase2ScaleFactor = 1.0f;
    /*CLA changable PI flag*/
    /*Graph debug*/

}
void TTPLPFC_calibrateOffset(volatile float32_t *ac_sensedOffset,
                             float32_t k1, float32_t k2, uint32_t adc_result_base, ADC_SOCNumber soc_number)
{
    int16_t offsetCalCounter = 0;

    EPWM_setCounterCompareValue(TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE, EPWM_COUNTER_COMPARE_B, 100);
    EPWM_setInterruptSource(TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE, EPWM_INT_TBCTR_D_CMPB);
    EPWM_setInterruptEventCount(TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE, TTPLPFC_CNTRL_ISR_FREQ_RATIO);
    EPWM_enableInterrupt(TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE);
    EPWM_clearEventTriggerInterruptFlag(TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE);


    offsetCalCounter = 0;
    while(offsetCalCounter < 20000)
    {
        if(EPWM_getEventTriggerInterruptStatus(
                TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE) == 1)
        {
            if(offsetCalCounter > 1000)
            {
                //
                //Offset sense
                //
                uint16_t raw_adc_x1 = ADC_readResult(adc_result_base, soc_number);
                *ac_sensedOffset =  k1 * (*ac_sensedOffset) +
                                        k2 * raw_adc_x1 * TTPLPFC_ADC_PU_SCALE_FACTOR;     
            }
            EPWM_clearEventTriggerInterruptFlag(TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE);
            offsetCalCounter++;
        }
    }
}

//
//initialization function
//
void cputimer_init(void)
{
    //
    // initialize CPU timers
    // Initialize timer period to maximum
    //
    CPUTimer_setPeriod(CPUTIMER0_BASE, DEVICE_SYSCLK_FREQ / 100); // 100Hz-10ms
    CPUTimer_setPeriod(CPUTIMER1_BASE, DEVICE_SYSCLK_FREQ / 10); // 10Hz-100ms
    CPUTimer_setPeriod(CPUTIMER2_BASE, DEVICE_SYSCLK_FREQ / 10000);//10KHz-100us

    //
    // Initialize pre-scale counter to divide by 1 (SYSCLKOUT)
    //
    CPUTimer_setPreScaler(CPUTIMER0_BASE, 0);
    CPUTimer_setPreScaler(CPUTIMER1_BASE, 0);
    CPUTimer_setPreScaler(CPUTIMER2_BASE, 0);

    //
    // Make sure timer is stopped
    //
    CPUTimer_stopTimer(CPUTIMER0_BASE);
    CPUTimer_stopTimer(CPUTIMER1_BASE);
    CPUTimer_stopTimer(CPUTIMER2_BASE);
    CPUTimer_setEmulationMode(CPUTIMER0_BASE, CPUTIMER_EMULATIONMODE_STOPAFTERNEXTDECREMENT);
    CPUTimer_setEmulationMode(CPUTIMER1_BASE, CPUTIMER_EMULATIONMODE_STOPAFTERNEXTDECREMENT);
    CPUTimer_setEmulationMode(CPUTIMER2_BASE, CPUTIMER_EMULATIONMODE_STOPAFTERNEXTDECREMENT);

    //
    // Reload all counter register with period value
    //
    CPUTimer_reloadTimerCounter(CPUTIMER0_BASE);
    CPUTimer_reloadTimerCounter(CPUTIMER1_BASE);
    CPUTimer_reloadTimerCounter(CPUTIMER2_BASE);

    CPUTimer_resumeTimer(CPUTIMER0_BASE);
    CPUTimer_resumeTimer(CPUTIMER1_BASE);
    CPUTimer_resumeTimer(CPUTIMER2_BASE);
}

void TTPLPFC_HAL_setupTrigForADC(uint32_t base)
{
    //
    // Select SOC from counter at ctr =CMPBD
    //
    EPWM_setADCTriggerSource(base, EPWM_SOC_A, EPWM_SOC_TBCTR_D_CMPB);

    //
    // set duty 0% initially
    //
    EPWM_setCounterCompareValue(base, EPWM_COUNTER_COMPARE_B, 100);

    //
    // Generate pulse on 1st even
    //
    EPWM_setADCTriggerEventPrescale(base, EPWM_SOC_A, 1);

    //
    // Enable SOC on A group
    //
    EPWM_enableADCTrigger(base, EPWM_SOC_A);

    //
    //SOCB Code
    //
    EPWM_setADCTriggerSource(base, EPWM_SOC_B, EPWM_SOC_TBCTR_D_CMPA );

    //
    // Generate pulse on 1st even
    //
    EPWM_setADCTriggerEventPrescale(base, EPWM_SOC_B, 1);

    //
    // Enable SOC on B group
    //
    EPWM_enableADCTrigger(base, EPWM_SOC_B);
}

void TTPLPFC_HAL_setupPWM(uint32_t base1, uint32_t base3,
                          uint16_t pwm_period_ticks, uint16_t pwm_db_ticks_ls,
                          uint16_t pwm_db_ticks_hs)
{

    //
    // Time Base SubModule Registers
    //
    EPWM_setPeriodLoadMode(base1, EPWM_PERIOD_SHADOW_LOAD);
    EPWM_setTimeBasePeriod(base1, pwm_period_ticks >> 1);
    EPWM_setTimeBaseCounter(base1, 0);
    EPWM_setPhaseShift(base1, 0);
    EPWM_setTimeBaseCounterMode(base1, EPWM_COUNTER_MODE_UP_DOWN);
    EPWM_setClockPrescaler(base1, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);

    EPWM_setPeriodLoadMode(base3, EPWM_PERIOD_SHADOW_LOAD);
    EPWM_setTimeBasePeriod(base3, pwm_period_ticks >> 1);
    EPWM_setTimeBaseCounter(base3, 0);
    EPWM_setPhaseShift(base3, 0);
    EPWM_setTimeBaseCounterMode(base3, EPWM_COUNTER_MODE_UP_DOWN);
    EPWM_setClockPrescaler(base3, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);

    //
    // Counter Compare Submodule Registers
    // set duty 0% initially
    //
    EPWM_setCounterCompareValue(base1, EPWM_COUNTER_COMPARE_A, 0);
    EPWM_disableCounterCompareShadowLoadMode(base1, EPWM_COUNTER_COMPARE_A);

    EPWM_setCounterCompareValue(base3, EPWM_COUNTER_COMPARE_A, 0);
    EPWM_setCounterCompareShadowLoadMode(base3, EPWM_COUNTER_COMPARE_A,
                                         EPWM_COMP_LOAD_ON_CNTR_ZERO);

    //
    // Action Qualifier SubModule Registers
    // Action disable.
    //
    HWREGH(base1 + EPWM_O_AQCTLA) = 0 ;
    HWREGH(base3 + EPWM_O_AQCTLA) = 0 ;
    HWREGH(base1 + EPWM_O_AQCTLB) = 0 ;
    HWREGH(base3 + EPWM_O_AQCTLB) = 0 ;

    //
    // CTR = CMPA@UP , set EPWMxA/B to 0
    //
    EPWM_setActionQualifierAction(base3, EPWM_AQ_OUTPUT_A ,
            EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(base3, EPWM_AQ_OUTPUT_B ,
            EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);

    //
    // CTR = CMPA@Down , set EPWMxA/B to 1
    //
    EPWM_setActionQualifierAction(base3, EPWM_AQ_OUTPUT_A ,
            EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(base3, EPWM_AQ_OUTPUT_B ,
            EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);

    //
    //AQCSFRC Active Register Reload From Shadow Options
    //
    EPWM_setActionQualifierContSWForceShadowMode(base1,
            EPWM_AQ_SW_SH_LOAD_ON_CNTR_ZERO);
    EPWM_setActionQualifierContSWForceShadowMode(base3,
            EPWM_AQ_SW_SH_LOAD_ON_CNTR_ZERO);

    //
    //Dead-band generator Submodule Registers
    //set DBCTL Load Mode.Set the RED and FED shadow load mode
    //
    EPWM_setDeadBandControlShadowLoadMode(base3, EPWM_DB_LOAD_ON_CNTR_ZERO);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(base3,
                                               EPWM_RED_LOAD_ON_CNTR_PERIOD);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(base3,
                                                EPWM_FED_LOAD_ON_CNTR_ZERO);

    //
    // Active high complementary PWMs - Set up the deadband
    //
    EPWM_setDeadBandCounterClock(base3, EPWM_DB_COUNTER_CLOCK_FULL_CYCLE);
    EPWM_setRisingEdgeDelayCount(base3, pwm_db_ticks_hs);
    EPWM_setFallingEdgeDelayCount(base3, pwm_db_ticks_hs);
    EPWM_setDeadBandDelayMode(base3, EPWM_DB_RED, true);
    EPWM_setDeadBandDelayMode(base3, EPWM_DB_FED, true);
    EPWM_setRisingEdgeDeadBandDelayInput(base3, EPWM_DB_INPUT_EPWMA);
    EPWM_setFallingEdgeDeadBandDelayInput(base3, EPWM_DB_INPUT_EPWMA);
    EPWM_setDeadBandDelayPolarity(base3, EPWM_DB_FED,
                                  EPWM_DB_POLARITY_ACTIVE_LOW);
    EPWM_setDeadBandDelayPolarity(base3, EPWM_DB_RED,
                                  EPWM_DB_POLARITY_ACTIVE_HIGH);

    //
    // configure PWM 1 as master and Phase 2,3 and 4 as slaves and
    // let it pass the sync in pulse from PWM1
    //
    EPWM_disablePhaseShiftLoad(base1);
    EPWM_setSyncOutPulseMode(base1, EPWM_SYNC_OUT_PULSE_ON_COUNTER_ZERO);

    EPWM_enablePhaseShiftLoad(EPWM2_BASE);
    EPWM_setSyncOutPulseMode(EPWM2_BASE, EPWM_SYNC_OUT_PULSE_ON_EPWMxSYNCIN);

    EPWM_enablePhaseShiftLoad(base3);
    EPWM_setSyncOutPulseMode(base3, EPWM_SYNC_OUT_PULSE_ON_EPWMxSYNCIN);
    EPWM_setPhaseShift(base3, 2);
    EPWM_setCountModeAfterSync(base3, EPWM_COUNT_MODE_UP_AFTER_SYNC);

}

void TTPLPFC_setupADC(void)
{

    //
    //Set ADCCLK divider to /2.
    //
    ADC_setPrescaler(ADCA_BASE, ADC_CLK_DIV_2_0);
    ADC_setPrescaler(ADCB_BASE, ADC_CLK_DIV_2_0);
    ADC_setPrescaler(ADCC_BASE, ADC_CLK_DIV_2_0);

    //
    //Power up the ADC.
    //
    ADC_enableConverter(ADCA_BASE);
    ADC_enableConverter(ADCB_BASE);
    ADC_enableConverter(ADCC_BASE);

    DEVICE_DELAY_US(1000);

    //
    //Setup conversion on ADC for PFC current and voltage.
    //Iin_sense:C6
    //
    ADC_setupSOC(TTPLPFC_IL_ADC_MODULE, TTPLPFC_IL_ADC_SOC_NO_1,
                 TTPLPFC_IL_ADC_TRIG_SOURCE_1, TTPLPFC_IL_ADC_PIN,
                 TTPLPFC_IL_ADC_ACQPS_SYS_CLKS);
    ADC_setupSOC(TTPLPFC_IL_ADC_MODULE, TTPLPFC_IL_ADC_SOC_NO_2,
                 TTPLPFC_IL_ADC_TRIG_SOURCE_2, TTPLPFC_IL_ADC_PIN,
                 TTPLPFC_IL_ADC_ACQPS_SYS_CLKS);


    ADC_setupSOC(TTPLPFC_VACL_ADC_MODULE, TTPLPFC_VACL_ADC_SOC_NO_1,
                 TTPLPFC_VACL_ADC_TRIG_SOURCE_1,
                 TTPLPFC_VACL_ADC_PIN, TTPLPFC_VACL_ADC_ACQPS_SYS_CLKS);
    ADC_setupSOC(TTPLPFC_VACL_ADC_MODULE, TTPLPFC_VACL_ADC_SOC_NO_2,
                 TTPLPFC_VACL_ADC_TRIG_SOURCE_2,
                 TTPLPFC_VACL_ADC_PIN, TTPLPFC_VACL_ADC_ACQPS_SYS_CLKS);


    ADC_setupSOC(TTPLPFC_VBUS_ADC_MODULE, TTPLPFC_VBUS_ADC_SOC_NO_1,
                 TTPLPFC_VBUS_ADC_TRIG_SOURCE_1,
                 TTPLPFC_VBUS_ADC_PIN, TTPLPFC_VBUS_ADC_ACQPS_SYS_CLKS);
    ADC_setupSOC(TTPLPFC_VBUS_ADC_MODULE, TTPLPFC_VBUS_ADC_SOC_NO_2,
                 TTPLPFC_VBUS_ADC_TRIG_SOURCE_2,
                 TTPLPFC_VBUS_ADC_PIN, TTPLPFC_VBUS_ADC_ACQPS_SYS_CLKS);
}

void TTPLPFC_setupProfilingGPIO(void)
{
    GPIO_setDirectionMode(TTPLPFC_GPIO_PROFILING1, GPIO_DIR_MODE_OUT);
    GPIO_setDirectionMode(TTPLPFC_GPIO_PROFILING2, GPIO_DIR_MODE_OUT);
    GPIO_setQualificationMode(TTPLPFC_GPIO_PROFILING1, GPIO_QUAL_SYNC);
    GPIO_setQualificationMode(TTPLPFC_GPIO_PROFILING2, GPIO_QUAL_SYNC);
    GPIO_setPinConfig(TTPLPFC_GPIO_PROFILING1_PIN_CONFIG);
    GPIO_setPinConfig(TTPLPFC_GPIO_PROFILING2_PIN_CONFIG);
}

void TTPLPFC_setupRelayGPIO(void)
{
    GPIO_setDirectionMode(TTPLPFC_GPIO_RELAY, GPIO_DIR_MODE_OUT);
    GPIO_setQualificationMode(TTPLPFC_GPIO_RELAY, GPIO_QUAL_SYNC);
    GPIO_setPinConfig(TTPLPFC_GPIO_RELAY_PIN_CONFIG);
}

void TTPLPFC_HAL_setPinsAsPWM(void)
{
    GPIO_writePin(TTPLPFC_LOW_FREQ_PWM_H_GPIO, 0);
    GPIO_writePin(TTPLPFC_LOW_FREQ_PWM_L_GPIO, 0);

    GPIO_writePin(TTPLPFC_HIGH_FREQ_PWM_H_GPIO, 0);
    GPIO_writePin(TTPLPFC_HIGH_FREQ_PWM_L_GPIO, 0);

    GPIO_setDirectionMode( TTPLPFC_LOW_FREQ_PWM_H_GPIO, GPIO_DIR_MODE_OUT);
    GPIO_setPadConfig(TTPLPFC_LOW_FREQ_PWM_H_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(TTPLPFC_LOW_FREQ_PWM_H_GPIO_PIN_CONFIG);

    GPIO_setDirectionMode(TTPLPFC_LOW_FREQ_PWM_L_GPIO, GPIO_DIR_MODE_OUT);
    GPIO_setPadConfig(TTPLPFC_LOW_FREQ_PWM_L_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(TTPLPFC_LOW_FREQ_PWM_L_GPIO_PIN_CONFIG);

    GPIO_setDirectionMode(TTPLPFC_HIGH_FREQ_PWM_H_GPIO, GPIO_DIR_MODE_OUT);
    GPIO_setPadConfig(TTPLPFC_HIGH_FREQ_PWM_H_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(TTPLPFC_HIGH_FREQ_PWM_H_GPIO_PIN_CONFIG);

    GPIO_setDirectionMode(TTPLPFC_HIGH_FREQ_PWM_L_GPIO, GPIO_DIR_MODE_OUT);
    GPIO_setPadConfig(TTPLPFC_HIGH_FREQ_PWM_L_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(TTPLPFC_HIGH_FREQ_PWM_L_GPIO_PIN_CONFIG);

}

void TTPLPFC_HAL_setupInterrupt(void)
{
    CPUTimer_enableInterrupt(
            TTPLPFC_C28x_INSTRUMENTATION_INTERRUPT_TRIG_CPUTIMER_BASE);
    CPUTimer_clearOverflowFlag(
            TTPLPFC_C28x_INSTRUMENTATION_INTERRUPT_TRIG_CPUTIMER_BASE);

    Interrupt_register(TTPLPFC_C28x_CONTROLISR_INTERRUPT, &ISR1);
    EPWM_setCounterCompareValue(TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE, EPWM_COUNTER_COMPARE_B, 100);
    EPWM_setInterruptSource(TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE, EPWM_INT_TBCTR_D_CMPB);
    EPWM_setInterruptEventCount(TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE, TTPLPFC_CNTRL_ISR_FREQ_RATIO);
    EPWM_enableInterrupt(TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE);
    EPWM_clearEventTriggerInterruptFlag(TTPLPFC_C28x_CONTROLISR_INTERRUPT_TRIG_PWM_BASE);

    Interrupt_clearACKGroup(TTPLPFC_C28x_CONTROLISR_INTERRUPT_PIE_GROUP_NO);
    Interrupt_enable(TTPLPFC_C28x_CONTROLISR_INTERRUPT);

    Interrupt_register(TTPLPFC_C28x_INSTRUMENTATION_INTERRUPT, &ISR2);
    Interrupt_enable(TTPLPFC_C28x_INSTRUMENTATION_INTERRUPT);
}


//--------------------------------- FRAME WORK --------------------------------
//
void A0(void)
{
    //
    // loop rate synchronizer for A-tasks
    //
    if(TTPLPFC_GET_TASK_A_TIMER_OVERFLOW_STATUS == 1)
    {
        TTPLPFC_CLEAR_TASK_A_TIMER_OVERFLOW_FLAG;   // clear flag

        (*A_Task_Ptr)();    // jump to an A Task (A1,A2,A3,...)

        vTimer0[0]++;       // virtual timer 0, instance 0 (spare)
    }
    // TTPLPFC_relayControl();
    // Comment out to allow only A tasks
    //
    Alpha_State_Ptr = &B0;
}

void B0(void)
{
    //
    // loop rate synchronizer for B-tasks
    //
    if(TTPLPFC_GET_TASK_B_TIMER_OVERFLOW_STATUS  == 1)
    {
        TTPLPFC_CLEAR_TASK_B_TIMER_OVERFLOW_FLAG;   // clear flag

        (*B_Task_Ptr)();    // jump to a B Task (B1,B2,B3,...)

        vTimer1[0]++;       // virtual timer 1, instance 0 (spare)
    }

    //
    // Allow A state tasks
    //
    Alpha_State_Ptr = &A0;
}

// A - TASKS (executed in every 10 msec)
void A1(void)
{
    //the next time CpuTimer0 'counter' reaches Period value go to A2
    A_Task_Ptr = &A1;
}
// B - TASKS (executed in every 100 msec)
void B1(void)
{
    //the next time CpuTimer1 'counter' reaches Period value go to B2
    B_Task_Ptr = &B2;
}
void B2(void) //  SPARE
{
    TTPLPFC_autoStart();
    //the next time CpuTimer1 'counter' reaches Period value go to B3
    B_Task_Ptr = &B3;
}
void B3(void) //  SPARE
{
    

    //
    //the next time CpuTimer1 'counter' reaches Period value go to B1
    //
    B_Task_Ptr = &B1;
}

//----------------autostart------------------------------//

void TTPLPFC_autoStart()
{

    if(TTPLPFC_guiVrms_Volts >= 75.0f)
    {
        if(TTPLPFC_autoStartSlew < 5)
        {
            TTPLPFC_autoStartSlew++;
        }

        if(TTPLPFC_autoStartSlew == 1)
        {
            TTPLPFC_board_Status.enum_boardStatus = boardStatus_Idle; 
            TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_defaultState;
        }

        if(TTPLPFC_autoStartSlew == 2)
        {

            DINT;
            SPLL_1PH_SOGI_config(&TTPLPFC_spll1, GRID_FREQ, TTPLPFC_CONTROL_ISR_FREQUENCY , 222.2862f, -222.034f);


            computeNotchFltrCoeff(&TTPLPFC_notch1,
                             (float32_t)(TTPLPFC_INSTRUMENTATION_ISR_FREQUENCY),
                                   (float32_t)(GRID_FREQ *2.0f) ,
                                   0.25f,
                                   0.00001f);

            computeNotchFltrCoeff(&TTPLPFC_notch2,
                            (float32_t)(TTPLPFC_INSTRUMENTATION_ISR_FREQUENCY) ,
                                   (float32_t)(GRID_FREQ*2.0f) ,
                                   0.25f,
                                   0.00001f);

            TTPLPFC_dutyPU = 0.01f;
            EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_SW_OUTPUT_LOW);
            EPWM_setActionQualifierContSWForceAction(TTPLPFC_LOW_FREQ_PWM_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_SW_OUTPUT_LOW);
            EPWM_setRisingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_PFC_PWM_PERIOD);
            EPWM_setFallingEdgeDelayCount(TTPLPFC_HIGH_FREQ_PWM_BASE, TTPLPFC_PFC_PWM_PERIOD);
            EINT;

            TTPLPFC_nonLinearVoltageLoopFlag = 0;

        }

        if(TTPLPFC_autoStartSlew == 3)
        {
            if(TTPLPFC_guiVrms_Volts < 150 )
            {
                TTPLPFC_thetaOffset_pu
                = TTPLPFC_LOW_LINE_INPUT_CAP_COMP_ADJUST;
            }
            else
            {
                TTPLPFC_thetaOffset_pu
                = TTPLPFC_HIGH_LINE_INPUT_CAP_COMP_ADJUST;
            }

            DINT;

            CMPSS_clearFilterLatchHigh(TTPLPFC_BOARD_PROTECTION_IL_CMPSS_BASE);
            CMPSS_clearFilterLatchLow(TTPLPFC_BOARD_PROTECTION_IL_CMPSS_BASE);
            // clear all the configured trip sources for the PWM module
            EPWM_clearTripZoneFlag(TTPLPFC_LOW_FREQ_PWM_BASE, ( EPWM_TZ_INTERRUPT_OST | EPWM_TZ_INTERRUPT_CBC | EPWM_TZ_INTERRUPT_DCAEVT1 ));
            EPWM_clearTripZoneFlag(TTPLPFC_HIGH_FREQ_PWM_BASE, ( EPWM_TZ_INTERRUPT_OST | EPWM_TZ_INTERRUPT_CBC | EPWM_TZ_INTERRUPT_DCAEVT1 ));

            TTPLPFC_board_Status.enum_boardStatus = boardStatus_NoFault;
            EINT;

        }
    }
    else
    {
        TTPLPFC_relayConnect = 0;
        TTPLPFC_autoStartSlew = 0;
        TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_defaultState;
        TTPLPFC_closeGiLoop = 0;
        TTPLPFC_closeGvLoop = 0;

    }
    if(TTPLPFC_autoStartSlew == 4)
    {

        DINT;

        TTPLPFC_vBusRefSlewed_pu = 0;

        TTPLPFC_gv.i6 = 0;
        TTPLPFC_gv.i10 = 0;

        TTPLPFC_gi.i10 = 0;
        TTPLPFC_gi.i6 = 0;

        TTPLPFC_closeGiLoop = 0;
        TTPLPFC_closeGvLoop = 0;

        TTPLPFC_firstTimeGvLoop = 1;

        TTPLPFC_stateSlew = 0;
        TTPLPFC_softStartDuty_ticks = 0;

        TTPLPFC_vBusRef_pu =
                TTPLPFC_VBUS_TYPICAL_VOLT / TTPLPFC_VDCBUS_MAX_SENSE_VOLT;

        TTPLPFC_ac_cur_ref_pu = 0.03f;

        TTPLPFC_ac_cur_ref_inst_pu = 0 ;
        TTPLPFC_ac_cur_ref_inst_prev_pu = 0;

        TTPLPFC_acSine = 0;
        TTPLPFC_acSine_Prev = 0;

        TTPLPFC_pwm_SwState.enum_pwmSwState = pwmSwState_normalOperation;

        EINT;
        TTPLPFC_autoStartSlew++;
    }
    
}

void computeNotchFltrCoeff(DCL_DF22 *coeff, float32_t Fs, float32_t notch_freq,
                           float32_t c1, float32_t c2)
{
    float32_t temp1;
    float32_t temp2;
    float32_t wn2;
    float32_t Ts;
    Ts = 1 / Fs;

    //
    // pre warp the notch frequency
    //
    wn2 = 2 * Fs * tanf(notch_freq * PI_VALUE * Ts);

    temp1 = 4 * Fs * Fs + 4 * wn2 * c2 * Fs + wn2 * wn2;
    temp2 = 1 / ( 4 * Fs * Fs + 4 * wn2 * c1 * Fs + wn2 * wn2);

    coeff->b0 = temp1 * temp2;
    coeff->b1 = (-8 * Fs * Fs + 2 * wn2 * wn2) * temp2;
    coeff->b2 = (4 * Fs * Fs - 4 * wn2 * c2 * Fs + wn2 * wn2) * temp2;
    coeff->a1 = (-8 * Fs * Fs + 2 * wn2 * wn2) * temp2;
    coeff->a2 = (4 * Fs * Fs - 4 * wn2 * c1 * Fs + wn2 * wn2) * temp2;

}

void TTPLPFC_HAL_setupCMPSS(uint32_t base1,
                            float32_t current_limit,
                            float32_t current_max_sense )
{
    //
    // Enable CMPSS
    //
    CMPSS_enableModule(base1);

    //
    // Use VDDA as the reference for comparator DACs
    //
    CMPSS_configDAC(base1,
        CMPSS_DACVAL_SYSCLK | CMPSS_DACREF_VDDA | CMPSS_DACSRC_SHDW);

    //
    // Set DAC to H~90% and L ~10% values
    //
    CMPSS_setDACValueHigh(base1,
                          2048 +
                          (int16_t)((float32_t)current_limit *
                                  (float32_t)2048.0 /
                                  (float32_t)current_max_sense));
    CMPSS_setDACValueLow(base1,
                         2048 -
                         (int16_t)((float32_t)current_limit *
                                 (float32_t)2048.0 /
                                 (float32_t)current_max_sense));

    //
    // High Comparator output is "not" inverted for high compare event
    // Low Comparator output is inverted for low compare event
    //
    CMPSS_configHighComparator(base1, CMPSS_INSRC_DAC );
    CMPSS_configLowComparator(base1, CMPSS_INSRC_DAC | CMPSS_INV_INVERTED);

    //
    // CMPSS_configFilterHigh(base, samplePrescale, sampleWindow, threshold);
    //
    CMPSS_configFilterHigh(base1, 2, 10, 7);
    CMPSS_configFilterLow(base1, 2, 10, 7);

    //
    // Reset filter logic & start filtering
    //
    CMPSS_initFilterHigh(base1);
    CMPSS_initFilterLow(base1);

    //
    // Configure CTRIPOUT path: Digital filter connect CTRIPOUT3
    //
    CMPSS_configOutputsHigh(base1, CMPSS_TRIP_FILTER | CMPSS_TRIP_FILTER);
    CMPSS_configOutputsLow(base1, CMPSS_TRIP_FILTER | CMPSS_TRIP_FILTER);

    //
    // REMOVED: CMPSS_setHysteresis(base1, 2); 
    // The F28379D does not support programmable hysteresis in software.
    //

    //
    // Clear the latched comparator events
    //
    CMPSS_clearFilterLatchHigh(base1);
    CMPSS_clearFilterLatchLow(base1);
}


void TTPLPFC_HAL_setupBoardProtection(uint32_t base1, uint32_t base3,
                                      float32_t current_limit,
                                      float32_t current_max_sense)
{
    //
    // Disable all the muxes first
    //
    XBAR_enableEPWMMux(XBAR_TRIP4, 0x00);

    //
    // REMOVED: ASysCtl_selectCMPHPMux() and ASysCtl_selectCMPLPMux()
    // The F28379D has hardware-fixed CMPSS inputs. You cannot use software 
    // to map analog pins to the CMPSS.
    //

    //
    // Set up AC_CUR CMPSS
    //
    TTPLPFC_HAL_setupCMPSS(TTPLPFC_BOARD_PROTECTION_IL_CMPSS_BASE,
                              current_limit, current_max_sense );

    //
    // Set source for XBAR TRIP4 (TRIP4) from the CMPSS for AC_CUR (CTRIP3)
    // Enables the mux values to be passed to the X-BAR trip signal
    //
    XBAR_setEPWMMuxConfig(XBAR_TRIP4, TTPLPFC_BOARD_PROTECTION_IL_XBAR_MUX_VAL);
    XBAR_enableEPWMMux(XBAR_TRIP4, TTPLPFC_BOARD_PROTECTION_IL_XBAR_MUX);

    //
    // Trip 4 is the input to the DCAHCOMPSEL. Output eventA1 when DCAH is set.
    //
    EPWM_selectDigitalCompareTripInput(base1, EPWM_DC_TRIP_TRIPIN4,
                                       EPWM_DC_TYPE_DCAH);
    EPWM_setTripZoneDigitalCompareEventCondition(base1,
                                                 EPWM_TZ_DC_OUTPUT_A1,
                                                 EPWM_TZ_EVENT_DCXH_HIGH);
    EPWM_setDigitalCompareEventSource(base1, EPWM_DC_MODULE_A, EPWM_DC_EVENT_1,
                                      EPWM_DC_EVENT_SOURCE_ORIG_SIGNAL);
    EPWM_setDigitalCompareEventSyncMode(base1, EPWM_DC_MODULE_A,
                                        EPWM_DC_EVENT_1,
                                        EPWM_DC_EVENT_INPUT_NOT_SYNCED);

    EPWM_selectDigitalCompareTripInput(base3,
                                       EPWM_DC_TRIP_TRIPIN4,
                                       EPWM_DC_TYPE_DCAH);
    EPWM_setTripZoneDigitalCompareEventCondition(base3,
                                                 EPWM_TZ_DC_OUTPUT_A1,
                                                 EPWM_TZ_EVENT_DCXH_HIGH);
    EPWM_setDigitalCompareEventSource(base3, EPWM_DC_MODULE_A, EPWM_DC_EVENT_1,
                                      EPWM_DC_EVENT_SOURCE_ORIG_SIGNAL);
    EPWM_setDigitalCompareEventSyncMode(base3, EPWM_DC_MODULE_A,
                                        EPWM_DC_EVENT_1,
                                        EPWM_DC_EVENT_INPUT_NOT_SYNCED);

    //
    // Enable the following trips Emulator Stop, TZ1-3 and DCAEVT1
    //
    EPWM_enableTripZoneSignals(base1, EPWM_TZ_SIGNAL_DCAEVT1);
    EPWM_enableTripZoneSignals(base3, EPWM_TZ_SIGNAL_DCAEVT1);

    //
    // Enable the following trips Emulator Stop: TZ6 in CBC mode.
    //
    EPWM_enableTripZoneSignals(base1, EPWM_TZ_SIGNAL_CBC6);
    EPWM_enableTripZoneSignals(base3, EPWM_TZ_SIGNAL_CBC6);

    //
    // What do we want the OST/CBC events to do?
    // TZA events can force EPWMxA LOW
    // TZB events can force EPWMxB LOW
    //
    EPWM_setTripZoneAction(base1, EPWM_TZ_ACTION_EVENT_TZA, EPWM_TZ_ACTION_LOW);
    EPWM_setTripZoneAction(base1, EPWM_TZ_ACTION_EVENT_TZB, EPWM_TZ_ACTION_LOW);
    EPWM_setTripZoneAction(base3, EPWM_TZ_ACTION_EVENT_TZA, EPWM_TZ_ACTION_LOW);
    EPWM_setTripZoneAction(base3, EPWM_TZ_ACTION_EVENT_TZB, EPWM_TZ_ACTION_LOW);

    //
    // Clear any spurious trip and trip flag
    //
    EPWM_clearTripZoneFlag(base1,
                           (EPWM_TZ_INTERRUPT_OST | EPWM_TZ_INTERRUPT_DCAEVT1));
    EPWM_clearTripZoneFlag(base3,
                           (EPWM_TZ_INTERRUPT_OST | EPWM_TZ_INTERRUPT_DCAEVT1));

    //
    // Force TZ event to start safe
    //
    EPWM_forceTripZoneEvent(base1, EPWM_TZ_FORCE_EVENT_OST);
    EPWM_forceTripZoneEvent(base3, EPWM_TZ_FORCE_EVENT_OST);
}
// End of File
//
