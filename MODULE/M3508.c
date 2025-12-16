#include "M3508.h"
#include "can.h"
#include <math.h>

//uint16_t current_speed2=0;
 int16_t current_speed;
 int16_t current_angle;
 int16_t current_A;
//CAN·¢ËÍ
void Send_motor(int16_t speed)
{

	     CAN_TxHeaderTypeDef TxHeader;
		uint32_t txMailbox;
    uint8_t motorData[8] = {0, 0, 0, 0, 0, 0, 0, 0};

    //motorData[0] = ID;
    motorData[0] = (uint8_t)(speed >> 8);
    motorData[1] = (uint8_t)speed;
	motorData[2] = (uint8_t)(speed >> 8);
    motorData[3] = (uint8_t)speed;
	motorData[4] = (uint8_t)(speed >> 8);
    motorData[5] = (uint8_t)speed;
	motorData[6] = (uint8_t)(speed >> 8);
    motorData[7] = (uint8_t)speed;

    TxHeader.StdId = 0x200;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.DLC = 8;
    TxHeader.TransmitGlobalTime = DISABLE;

//     ·¢ËÍCANÏûÏ¢

HAL_CAN_AddTxMessage(&hcan1, &TxHeader, motorData, &txMailbox);
}

//void Send_motor2(uint16_t speed2)
//{
//
//	     CAN_TxHeaderTypeDef TxHeader2;
//		uint32_t txMailbox2;
//    uint8_t motorData2[8] = {0, 0, 0, 0, 0, 0, 0, 0};
//
//    //motorData[0] = ID;
//    motorData2[2] = (uint8_t)(speed2 >> 8);
//    motorData2[3] = (uint8_t)speed2;
//
//    TxHeader2.StdId = 0x1FF;
//    TxHeader2.RTR = CAN_RTR_DATA;
//    TxHeader2.IDE = CAN_ID_STD;
//    TxHeader2.DLC = 8;
//    TxHeader2.TransmitGlobalTime = DISABLE;
//
////     ·¢ËÍCANÏûÏ¢
//
//HAL_CAN_AddTxMessage(&hcan1, &TxHeader2, motorData2, &txMailbox2);
//}

//void Send_Motor(uint16_t speed,uint16_t speed2){
//	Send_motor(speed);
//	Send_motor2(speed2);
//
//}

//CAN½ÓÊÕ
uint16_t Receive_motor(void)
{
//	CAN_RxHeaderTypeDef RxHeader;
//	uint8_t Rxdata[8];
//	uint16_t current_speed=0;
////	if (HAL_CAN_GetRxMessage(&hcan2, CAN_RX_FIFO0, &RxHeader, Rxdata) == HAL_OK) {
//	HAL_StatusTypeDef Status= HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxHeader, Rxdata);
//	if ( Status==HAL_OK ) {
//
//		if (RxHeader.StdId == 0x201){
//			current_speed = (Rxdata[0] << 8) | Rxdata[1];
//		}
//	}
	uint16_t b=current_speed;

	return b;
}


//uint16_t Receive_motor2(void)
//{
////	CAN_RxHeaderTypeDef RxHeader2;
////	uint8_t Rxdata2[8];
////	uint16_t current_speed2=0;
////	if (HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxHeader2, Rxdata2) == HAL_OK) {
////		if (RxHeader2.StdId == 0x206){
////			current_speed2 = (Rxdata2[0] << 8) | Rxdata2[1];
////		}
////	}
////	return current_speed2;
//	uint16_t a=current_speed2;

//	return a;
//}



//uint16_t Use_Receive_motor(void) {
//
//    uint16_t speed_readback = Receive_motor();

//    return speed_readback;
//}

//uint16_t Use_Receive_motor2(void) {
//
//    uint16_t speed_readback2 = Receive_motor2();

//    return speed_readback2;
//}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan){
	CAN_RxHeaderTypeDef RxHeader;
	uint8_t Rxdata[8];

	//uint16_t current_speed=0;
	if (HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxHeader, Rxdata)== HAL_OK ) {

		if (RxHeader.StdId == 0x201){
			current_speed = (Rxdata[2] << 8) | Rxdata[3];
//		}
//		if (RxHeader.StdId == 0x201){
			current_angle =(Rxdata[0] << 8) | Rxdata[1];
//		}
//		if (RxHeader.StdId == 0x201){
			current_A =(Rxdata[4] << 8) | Rxdata[5];
		}
//		if (RxHeader.StdId == 0x206){
//			current_speed2 = (Rxdata[2] << 8) | Rxdata[3];
//		}
	}

//	CAN_RxHeaderTypeDef RxHeader2;
//	uint8_t Rxdata2[8];
//	//uint16_t current_speed2=0;
//	if (HAL_CAN_GetRxMessage(&hcan2, CAN_RX_FIFO0, &RxHeader2, Rxdata2) == HAL_OK) {
//		if (RxHeader2.StdId == 0x206){
//			current_speed2 = (Rxdata2[2] << 8) | Rxdata2[3];
//		}
//	}

}

//void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan){
//	CAN_RxHeaderTypeDef RxHeader2;
//	uint8_t Rxdata2[8];
//	//uint16_t current_speed2=0;
//	if (HAL_CAN_GetRxMessage(&hcan2, CAN_RX_FIFO1, &RxHeader2, Rxdata2) == HAL_OK) {
//		if (RxHeader2.StdId == 0x206){
//			current_speed2 = (Rxdata2[2] << 8) | Rxdata2[3];
//		}
//	}
//}

//¹ýÂËÆ÷
void CAN_FilterConfig()
{
        CAN_FilterTypeDef filterConfig;
        filterConfig.FilterActivation = CAN_FILTER_ENABLE;

    filterConfig.FilterBank = 0;

    filterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;//CAN_RX_FIFO1

    filterConfig.FilterIdHigh = 0x000;
    filterConfig.FilterIdLow = 0x000;
    filterConfig.FilterMaskIdHigh = 0x000;
    filterConfig.FilterMaskIdLow = 0x000;
    filterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
    filterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
    HAL_CAN_ConfigFilter(&hcan1, &filterConfig);

}
