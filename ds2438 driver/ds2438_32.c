/****************************************Copyright (c)****************************************************
**--------------File Info---------------------------------------------------------------------------------
** File Name:           ds2438_32.c
** Last modified Date:  2025-1-10
** Last Version:        V1.9
** Descriptions:        Last version
**
**--------------------------------------------------------------------------------------------------------
** Created By:          TKJ
** Created date:        2024-12-03
** Version:             V1.0
** Descriptions:        First version
**
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "global.h"
uint8_t 	DS2438_page0[8] ={0},DS2438_page1[8] ={0};
float	ResultAll[4] ={0};  //[0]:温度@℃，[1]:电压@V，[2]：电流@mA，[3]：ICA@mAh
unsigned char connectflag = 0;
int ReadingSensor;


unsigned char DS2438_ID[MaxSensorNum][8];	// 存检测到的传感器DS2438_ID的数组,前面的维数代表单根线传感器数量上限
unsigned char DS2438_SensorNum;			// 检测到的传感器数量(从1开始，例如显示1代表1个，8代表8个)


int LastDiscrepancy = 0;
int LastDeviceFlag = FALSE;
int LastFamilyDiscrepancy = 0;
int device_count = 0;
unsigned char ROM_NO[MaxSensorNum][ROM_SIZE];  // 存储找到的设备的ROM号
int foundIDCount = 0;  // 已找到的设备ID数量

// 全局变量，用于存储找到的设备的ID
unsigned char foundIDs[2][ROM_SIZE]={0}; 
unsigned char U2ID[ROM_SIZE]={0}; 
unsigned char U3ID[ROM_SIZE]={0}; //u3测到的电压要大点
unsigned char now_readingID[ROM_SIZE]={0};
int now_reading = 0;
float buff[4];


uint8_t i,j,num=0;
float voltage, temperature, current, capacity = 0;
char msg[50];
float temp_vol1 = 0;
float temp_vol2 = 0;//暂存电压数据，区分芯片位置，电压稍高的是U2，低的是U3


unsigned char deviceID[ROM_SIZE]; // 存储找到的设备ID
int searchResult;
int searchfailed_flag = 0;





/*********************************************************************************************************
* Function name:        DS2438Init					ok
* Descriptions:         用于初始化
* input parameters:     无
* output parameters:    无
* Returned value:       无
*********************************************************************************************************/

void DS2438Init(void)
{
	for (int i = 1; i <= 8; i++) 
	{
		Onewire_flag = i;
    DS2438Rst();
		DS2438_EnableIAD();//Enable Current measurement
		DS2438_EnableCA();//Enable Current accumulator
		DS2438_SelectInputSource(DS2438_INPUT_VOLTAGE_VAD);
	}
}
//void DS2438Init_2(void)
//{
//    DS2438Rst();
//		DS2438_EnableIAD();//Enable Current measurement
//		DS2438_EnableCA();//Enable Current accumulator
//		DS2438_SelectInputSource(DS2438_INPUT_VOLTAGE_VAD);
//}


/*********************************************************************************************************
* Function name:        DS2438Rst									ok
* Descriptions:         用于单总线DS2438复位
* input parameters:     无
* output parameters:    无
* Returned value:       1，0
*********************************************************************************************************/

int DS2438Rst(void)			//OK                         
{	
//	connectflag = 9;
//	SET_DQ(1);
//	SET_DIR(1);			//output
//  SET_DQ(0);	    //set low	
//	delay_us(500);	//500us		
//	SET_DQ(1);     	//set high		  
//	delay_us(15);		//70us
//	SET_DIR(0);			//input 

//	if(DQ_READ == GPIO_PIN_RESET)
//	{
//		connectflag = 1;
//	}
//	SET_DIR(1);
//	delay_us(500);
//	return connectflag;//返回低电平成功返回1；失败返回0
	connectflag = 0;

	switch (Onewire_flag) {
			case 1:
					SET_DQ_1(1);
					SET_DIR_1(1);			//output
					SET_DQ_1(0);	    //set low	
					delay_us(500);	//500us		
					SET_DQ_1(1);     	//set high		  
					delay_us(15);		//70us
					SET_DIR_1(0);			//input 
					if(DQ_READ_1 == GPIO_PIN_RESET)
					{
						connectflag = 1;
					}
					SET_DIR_1(1);
					delay_us(500);
					break;
					
			case 2:
					SET_DQ_2(1);
					SET_DIR_2(1);			//output
					SET_DQ_2(0);	    //set low	
					delay_us(500);	//500us		
					SET_DQ_2(1);     	//set high		  
					delay_us(15);		//70us
					SET_DIR_2(0);			//input 
					if(DQ_READ_2 == GPIO_PIN_RESET)
					{
						connectflag = 1;
					}
					SET_DIR_2(1);
					delay_us(500);
					break;
			case 3:
					SET_DQ_3(1);
					SET_DIR_3(1);			//output
					SET_DQ_3(0);	    //set low	
					delay_us(500);	//500us		
					SET_DQ_3(1);     	//set high		  
					delay_us(15);		//70us
					SET_DIR_3(0);			//input 
					if(DQ_READ_3 == GPIO_PIN_RESET)
					{
						connectflag = 1;
					}
					SET_DIR_3(1);
					delay_us(500);
					break;
			case 4:
					SET_DQ_4(1);
					SET_DIR_4(1);			//output
					SET_DQ_4(0);	    //set low	
					delay_us(500);	//500us		
					SET_DQ_4(1);     	//set high		  
					delay_us(15);		//70us
					SET_DIR_4(0);			//input 
					if(DQ_READ_4 == GPIO_PIN_RESET)
					{
						connectflag = 1;
					}
					SET_DIR_4(1);
					delay_us(500);
					break;
			case 5:
					SET_DQ_5(1);
					SET_DIR_5(1);			//output
					SET_DQ_5(0);	    //set low	
					delay_us(500);	//500us		
					SET_DQ_5(1);     	//set high		  
					delay_us(15);		//70us
					SET_DIR_5(0);			//input 
					if(DQ_READ_5 == GPIO_PIN_RESET)
					{
						connectflag = 1;
					}
					SET_DIR_5(1);
					delay_us(500);
					break;				
			case 6:
					SET_DQ_6(1);
					SET_DIR_6(1);			//output
					SET_DQ_6(0);	    //set low	
					delay_us(500);	//500us		
					SET_DQ_6(1);     	//set high		  
					delay_us(15);		//70us
					SET_DIR_6(0);			//input 
					if(DQ_READ_6 == GPIO_PIN_RESET)
					{
						connectflag = 1;
					}
					SET_DIR_6(1);
					delay_us(500);
					break;				
			case 7:
					SET_DQ_7(1);
					SET_DIR_7(1);			//output
					SET_DQ_7(0);	    //set low	
					delay_us(500);	//500us		
					SET_DQ_7(1);     	//set high		  
					delay_us(15);		//70us
					SET_DIR_7(0);			//input 
					if(DQ_READ_7 == GPIO_PIN_RESET)
					{
						connectflag = 1;
					}
					SET_DIR_7(1);
					delay_us(500);
					break;				
			case 8:
					SET_DQ_8(1);
					SET_DIR_8(1);			//output
					SET_DQ_8(0);	    //set low	
					delay_us(500);	//500us		
					SET_DQ_8(1);     	//set high		  
					delay_us(15);		//70us
					SET_DIR_8(0);			//input 
					if(DQ_READ_8 == GPIO_PIN_RESET)
					{
						connectflag = 1;
					}
					SET_DIR_8(1);
					delay_us(500);
					break;									
			default:
					printf("DS2438Rst defeated\n");
					break;
}

return connectflag;//返回低电平成功返回1；失败返回0




	
}




/*********************************************************************************************************
* Function name:        DS2438_ReadPage                                     ok
* Descriptions:         用于读一页数据并返回该页数据
* input parameters:     页数，页内容存放数组
* output parameters:    该页数据
* Returned value:       0，1
*********************************************************************************************************/

// Read one page of data, return page data
uint8_t DS2438_ReadPage(uint8_t page_number, uint8_t* page_data)
{
		int j;
    if (page_number > 0x07)//there are only pages from 0x00 to 0x07
        return DS2438_BAD_PARAM;
    else
    {
        if (DS2438Rst())// Reset sequence
        {
						OneWire_WriteByte(MATCH_ROM);
						for(j=0;j<8;j++)
						{
							OneWire_WriteByte(now_readingID[j]);
						}
						
            OneWire_WriteByte(RECALL_MEM);
            OneWire_WriteByte(page_number);//page number from which to recall memory
            if (DS2438Rst())// Reset sequence
            {
								//ID匹配
								OneWire_WriteByte(MATCH_ROM);
								for(j=0;j<8;j++)
								{
									OneWire_WriteByte(now_readingID[j]);
								}
								//ID匹配
                // Read scratchpad command
                OneWire_WriteByte(READ_SP);
                //  which scratchpad page number to read from
                OneWire_WriteByte(page_number);
                // Read nine bytes
                for (uint8_t i = 0; i < 9; i++) //eight 8-byte pages, 9th byte contains a cyclic redundancy check (CRC) byte
                {
                    page_data[i] = OneWire_ReadByte();
                }
                return DS2438_OP_SUCCESS;
            }
        }
    }
    return DS2438_DEV_NOT_FOUND;
}

uint8_t DS2438_ReadPage_withoutID(uint8_t page_number, uint8_t* page_data)//不用id读page    ok
{
    if (page_number > 0x07)//there are only pages from 0x00 to 0x07
        return DS2438_BAD_PARAM;
    else
    {
        if (DS2438Rst())// Reset sequence
        {
						
						
						OneWire_WriteByte(SKIP_ROM);
            OneWire_WriteByte(RECALL_MEM);
            OneWire_WriteByte(page_number);//page number from which to recall memory
            if (DS2438Rst())// Reset sequence
            {
								OneWire_WriteByte(SKIP_ROM);
                // Read scratchpad command
                OneWire_WriteByte(READ_SP);
                //  which scratchpad page number to read from
                OneWire_WriteByte(page_number);
                // Read nine bytes
                for (uint8_t i = 0; i < 9; i++) //eight 8-byte pages, 9th byte contains a cyclic redundancy check (CRC) byte
                {
                    page_data[i] = OneWire_ReadByte();
                }
                return DS2438_OP_SUCCESS;
            }
        }
    }
    return DS2438_DEV_NOT_FOUND;
}

/*********************************************************************************************************
* Function name:        OneWire_ReadByte                                     ok
* Descriptions:         用于读1Byte数据并返回该Byte
* input parameters:     无
* output parameters:    该Byte
* Returned value:       ...
*********************************************************************************************************/
int OneWire_ReadByte(void)
{
    int bit, result=0;
    for (bit = 0; bit < 8; bit++)
    {
        // shift the result to get it ready for the next bit
        result >>= 1;
        // if result is one, then set MS bit (first set Bit gets shifted to LSB)
        if (OneWire_ReadBit())
            result |= 0x80;
    }
    return result;
}
/*********************************************************************************************************
* Function name:        OneWire_ReadBit                                     ok
* Descriptions:         用于读1Bit数据并返回该Bit
* input parameters:     无
* output parameters:    该Byte
* Returned value:       ...
*********************************************************************************************************/
int OneWire_ReadBit(void)
{
    int result;
switch (Onewire_flag) 
		{
			case 1:
					SET_DQ_1(0); // Drives DQ low
					delay_us(7); // Complete the Read Low Time
					SET_DQ_1(1); // Releases the bus
					delay_us(10);//get to sampling window
					if(DQ_READ_1 == GPIO_PIN_SET)
					{
						result = 1;
					}
					else
					{
						result = 0;
					}// Sample the bit value from the slave
					delay_us(60); // Complete the Time Slot time and Recovery Time
					break;
			case 2:
					SET_DQ_2(0); // Drives DQ low
					delay_us(7); // Complete the Read Low Time
					SET_DQ_2(1); // Releases the bus
					delay_us(10);//get to sampling window
					if(DQ_READ_2 == GPIO_PIN_SET)
					{
						result = 1;
					}
					else
					{
						result = 0;
					}// Sample the bit value from the slave
					delay_us(60); // Complete the Time Slot time and Recovery Time
					break;
			case 3:
					SET_DQ_3(0); // Drives DQ low
					delay_us(7); // Complete the Read Low Time
					SET_DQ_3(1); // Releases the bus
					delay_us(10);//get to sampling window
					if(DQ_READ_3 == GPIO_PIN_SET)
					{
						result = 1;
					}
					else
					{
						result = 0;
					}// Sample the bit value from the slave
					delay_us(60); // Complete the Time Slot time and Recovery Time
					break;
			case 4:
					SET_DQ_4(0); // Drives DQ low
					delay_us(7); // Complete the Read Low Time
					SET_DQ_4(1); // Releases the bus
					delay_us(10);//get to sampling window
					if(DQ_READ_4 == GPIO_PIN_SET)
					{
						result = 1;
					}
					else
					{
						result = 0;
					}// Sample the bit value from the slave
					delay_us(60); // Complete the Time Slot time and Recovery Time
					break;
			case 5:
					SET_DQ_5(0); // Drives DQ low
					delay_us(7); // Complete the Read Low Time
					SET_DQ_5(1); // Releases the bus
					delay_us(10);//get to sampling window
					if(DQ_READ_5 == GPIO_PIN_SET)
					{
						result = 1;
					}
					else
					{
						result = 0;
					}// Sample the bit value from the slave
					delay_us(60); // Complete the Time Slot time and Recovery Time
					break;
			case 6:
					SET_DQ_6(0); // Drives DQ low
					delay_us(7); // Complete the Read Low Time
					SET_DQ_6(1); // Releases the bus
					delay_us(10);//get to sampling window
					if(DQ_READ_6 == GPIO_PIN_SET)
					{
						result = 1;
					}
					else
					{
						result = 0;
					}// Sample the bit value from the slave
					delay_us(60); // Complete the Time Slot time and Recovery Time
					break;
			case 7:
					SET_DQ_7(0); // Drives DQ low
					delay_us(7); // Complete the Read Low Time
					SET_DQ_7(1); // Releases the bus
					delay_us(10);//get to sampling window
					if(DQ_READ_7 == GPIO_PIN_SET)
					{
						result = 1;
					}
					else
					{
						result = 0;
					}// Sample the bit value from the slave
					delay_us(60); // Complete the Time Slot time and Recovery Time
					break;
			case 8:
					SET_DQ_8(0); // Drives DQ low
					delay_us(7); // Complete the Read Low Time
					SET_DQ_8(1); // Releases the bus
					delay_us(10);//get to sampling window
					if(DQ_READ_8 == GPIO_PIN_SET)
					{
						result = 1;
					}
					else
					{
						result = 0;
					}// Sample the bit value from the slave
					delay_us(60); // Complete the Time Slot time and Recovery Time
					break;
			default:
					printf("OneWire_ReadBit defeated\n");
					break;
    return result;
		}
    return result;
}





/*********************************************************************************************************
* Function name:        DS2438_WritePage					ok
* Descriptions:         往页里面写八位数据
* input parameters:     页数，内容
* output parameters:    无
* Returned value:       1，0
*********************************************************************************************************/
uint8_t DS2438_WritePage(uint8_t page_number, uint8_t * page_data) //ok
{
		int j;
    if (page_number > 0x07)//there are only pages 0x00 to 0x07
        return DS2438_BAD_PARAM;
    else
    {
        // Reset sequence
				
        if (DS2438Rst())
        {
            // Skip ROM command
            OneWire_WriteByte(SKIP_ROM);
            // Write scratchpad command
						//ID匹配
						DS2438Rst();
						OneWire_WriteByte(MATCH_ROM);
						for(j=0;j<8;j++)
						{
							OneWire_WriteByte(now_readingID[j]);
						}
						//ID匹配
            OneWire_WriteByte(WRITE_SP);
            // Write page number followed by page data
            OneWire_WriteByte(page_number);
            for (uint8_t i = 0; i < 9; i++)
            {
                OneWire_WriteByte(page_data[i]);
            }
            if (DS2438Rst())
            {
                // Skip ROM command
                OneWire_WriteByte(SKIP_ROM);
                // Copy scratchpad command
								//ID匹配
								DS2438Rst();
								OneWire_WriteByte(MATCH_ROM);
								for(j=0;j<8;j++)
								{
									OneWire_WriteByte(now_readingID[j]);
								}
								//ID匹配							
                OneWire_WriteByte(COPY_SP);
                // Write page number
                OneWire_WriteByte(page_number);
                return DS2438_OP_SUCCESS;
            }
        }
    }
    return DS2438_DEV_NOT_FOUND;
}

uint8_t DS2438_WritePage_withoutID(uint8_t page_number, uint8_t * page_data) //不用id写page			ok
{
		int j;
    if (page_number > 0x07)//there are only pages 0x00 to 0x07
        return DS2438_BAD_PARAM;
    else
    {
        // Reset sequence
				
        if (DS2438Rst())
        {
            // Skip ROM command
            OneWire_WriteByte(SKIP_ROM);
            // Write scratchpad command
            OneWire_WriteByte(WRITE_SP);
            // Write page number followed by page data
            OneWire_WriteByte(page_number);
            for (uint8_t i = 0; i < 9; i++)
            {
                OneWire_WriteByte(page_data[i]);
            }
            if (DS2438Rst())
            {
                // Skip ROM command
                OneWire_WriteByte(SKIP_ROM);
                // Copy scratchpad command		
                OneWire_WriteByte(COPY_SP);
                // Write page number
                OneWire_WriteByte(page_number);
                return DS2438_OP_SUCCESS;
            }
        }
    }
    return DS2438_DEV_NOT_FOUND;
}
/*********************************************************************************************************
* Function name:        OneWire_WriteByte					ok
* Descriptions:         写八位数据
* input parameters:     写入内容
* output parameters:    无
* Returned value:       无
*********************************************************************************************************/
void OneWire_WriteByte(int data)
{
    int bit;

    // Loop to write each bit in the byte, LS-bit first
    for (bit = 0; bit < 8; bit++)
    {
        OneWire_WriteBit(data & 0x01);
        // shift the data byte for the next bit
        data >>= 1;
    }

}
/*********************************************************************************************************
* Function name:        OneWire_WriteBit				ok
* Descriptions:         写1bit数据
* input parameters:     写入内容
* output parameters:    无
* Returned value:       无
*********************************************************************************************************/

void OneWire_WriteBit(int bit)
{
switch (Onewire_flag) 
	{
    case 1:
				
					 if (bit)
						{
							// Write '1' bit
							SET_DQ_1(0); // Drives DQ low
							delay_us(10); // Complete the Write 1 Low Time time
							SET_DQ_1(1); // Releases the bus
							delay_us(70); // Complete the Time Slot time and Recovery Time
						}
						else
						{
							// Write '0' bit
							SET_DQ_1(0); // Drives DQ low
							delay_us(70); // Complete the Write 0 Low Time and Time Slot time
							SET_DQ_1(1); // Releases the bus
							delay_us(10);// Complete the Recovery Time
						}
				
        break;
    case 2:
				
					if (bit)
							{
								// Write '1' bit
								SET_DQ_2(0); // Drives DQ low
								delay_us(10); // Complete the Write 1 Low Time time
								SET_DQ_2(1); // Releases the bus
								delay_us(70); // Complete the Time Slot time and Recovery Time
							}
							else
							{
								// Write '0' bit
								SET_DQ_2(0); // Drives DQ low
								delay_us(70); // Complete the Write 0 Low Time and Time Slot time
								SET_DQ_2(1); // Releases the bus
								delay_us(10);// Complete the Recovery Time
							}
				
        break;
    case 3:
				
					if (bit)
							{
								// Write '1' bit
								SET_DQ_3(0); // Drives DQ low
								delay_us(10); // Complete the Write 1 Low Time time
								SET_DQ_3(1); // Releases the bus
								delay_us(70); // Complete the Time Slot time and Recovery Time
							}
							else
							{
								// Write '0' bit
								SET_DQ_3(0); // Drives DQ low
								delay_us(70); // Complete the Write 0 Low Time and Time Slot time
								SET_DQ_3(1); // Releases the bus
								delay_us(10);// Complete the Recovery Time
							}
				
        break;
    case 4:
        if (bit)
				{
					// Write '1' bit
					SET_DQ_4(0); // Drives DQ low
					delay_us(10); // Complete the Write 1 Low Time time
					SET_DQ_4(1); // Releases the bus
					delay_us(70); // Complete the Time Slot time and Recovery Time
				}
				else
				{
					// Write '0' bit
					SET_DQ_4(0); // Drives DQ low
					delay_us(70); // Complete the Write 0 Low Time and Time Slot time
					SET_DQ_4(1); // Releases the bus
					delay_us(10);// Complete the Recovery Time
				}
        break;
		case 5:
        if (bit)
				{
					// Write '1' bit
					SET_DQ_5(0); // Drives DQ low
					delay_us(10); // Complete the Write 1 Low Time time
					SET_DQ_5(1); // Releases the bus
					delay_us(70); // Complete the Time Slot time and Recovery Time
				}
				else
				{
					// Write '0' bit
					SET_DQ_5(0); // Drives DQ low
					delay_us(70); // Complete the Write 0 Low Time and Time Slot time
					SET_DQ_5(1); // Releases the bus
					delay_us(10);// Complete the Recovery Time
				}
        break;
		case 6:
        if (bit)
				{
					// Write '1' bit
					SET_DQ_6(0); // Drives DQ low
					delay_us(10); // Complete the Write 1 Low Time time
					SET_DQ_6(1); // Releases the bus
					delay_us(70); // Complete the Time Slot time and Recovery Time
				}
				else
				{
					// Write '0' bit
					SET_DQ_6(0); // Drives DQ low
					delay_us(70); // Complete the Write 0 Low Time and Time Slot time
					SET_DQ_6(1); // Releases the bus
					delay_us(10);// Complete the Recovery Time
				}
        break;
		case 7:
        if (bit)
				{
					// Write '1' bit
					SET_DQ_7(0); // Drives DQ low
					delay_us(10); // Complete the Write 1 Low Time time
					SET_DQ_7(1); // Releases the bus
					delay_us(70); // Complete the Time Slot time and Recovery Time
				}
				else
				{
					// Write '0' bit
					SET_DQ_7(0); // Drives DQ low
					delay_us(70); // Complete the Write 0 Low Time and Time Slot time
					SET_DQ_7(1); // Releases the bus
					delay_us(10);// Complete the Recovery Time
				}
        break;
		case 8:
        if (bit)
				{
					// Write '1' bit
					SET_DQ_8(0); // Drives DQ low
					delay_us(10); // Complete the Write 1 Low Time time
					SET_DQ_8(1); // Releases the bus
					delay_us(70); // Complete the Time Slot time and Recovery Time
				}
				else
				{
					// Write '0' bit
					SET_DQ_8(0); // Drives DQ low
					delay_us(70); // Complete the Write 0 Low Time and Time Slot time
					SET_DQ_8(1); // Releases the bus
					delay_us(10);// Complete the Recovery Time
				}
        break;
    default:
        printf("DS2438_WritePage defeated\n");
        break;
	}
}


/*********************************************************************************************************
* Function name:        DS2438_EnableIAD，DS2438_DisableIAD				ok
* Descriptions:         ICA使能相关
* input parameters:     无
* output parameters:    无
* Returned value:       1，0
*********************************************************************************************************/
int8_t DS2438_EnableIAD(void)// Enable current measurements and ICA
{
    uint8_t page_data[9];
    //Enable Current A/D Control Bit (Set bit 0 in byte 0 of page 0)
    if (DS2438_ReadPage_withoutID(0x00, page_data))//read Page 0 successful?
    {
        // set bit 0 - ICA bit
        page_data[0] |= 0x01;
        return DS2438_WritePage_withoutID(0x00, page_data);//write Page 0 successful?
    }
    return DS2438_ERROR;
}

uint8_t DS2438_DisableIAD(void)// Disable current measurements and ICA
{
    // Clear bit 0 in byte 0 of page 0
    uint8_t page_data[9];
    if (DS2438_ReadPage_withoutID(0x00, page_data))//read Page 0 successful?
    {
        // Clear bit 0 - ICA bit
        page_data[0] = page_data[0] & (~0x01);
        return DS2438_WritePage_withoutID(0x00, page_data);
    }
    return DS2438_ERROR;
}
/*********************************************************************************************************
* Function name:        DS2438_EnableCA，DS2438_DisableCA				ok
* Descriptions:         CA使能相关
* input parameters:     无
* output parameters:    无
* Returned value:       1，0
*********************************************************************************************************/
uint8_t DS2438_EnableCA(void)
{
    // Set bit 1 in byte 0 of page 0 -  - CA bit
    uint8_t page_data[9];
    if (DS2438_ReadPage_withoutID(0x00, page_data))//read Page 0 successful?
    {
        // set bit 1 - CA bit
        page_data[0] = page_data[0] | 0x02;
        return DS2438_WritePage_withoutID(0x00, page_data);
    }
    return DS2438_ERROR;

}

uint8_t DS2438_DisableCA(void)
{
    // Clear bit 1 in byte 0 of page 0-  - CA bit
    uint8_t page_data[9];
    if (DS2438_ReadPage_withoutID(0x00, page_data))//read Page 0 successful?
    {
        // Clear bit 1  - CA bit
        page_data[0] = page_data[0] & (~0x02);
        return DS2438_WritePage_withoutID(0x00, page_data);//write current Byte 0 with bit 1 cleared
    }
    return DS2438_ERROR;
}

/*********************************************************************************************************
* Function name:        DS2438_GetICA，DS2438_GetCapacity_mAh             ok
* Descriptions:         获得电流累加值，电量。直接调用DS2438_GetCapacity_mAh(&capacity)，电量数据存在capacity
* input parameters:     无
* output parameters:    无
* Returned value:       1，0
*********************************************************************************************************/
uint8_t DS2438_GetICA(uint8_t* ica)
{
    // Read byte 4 of page 1 - ICA byte
    uint8_t page_data[9];
    if (DS2438_ReadPage(0x01, page_data))
    {
        *ica = page_data[4];
        return DS2438_OP_SUCCESS;
    }
    return DS2438_ERROR;
}

uint8_t DS2438_GetCapacity_mAh(float* capacity_mAh)
{
    uint8_t ica = 0;
		float resistor;
		if(now_reading == U3)
		{
			resistor = DS2438_SENSE_RESISTOR_U3;
		}
		else if(now_reading == U2)
		{
			resistor = DS2438_SENSE_RESISTOR_U2;
		}
    if (DS2438_GetICA(&ica))//get ICA byte as int
    {
        //calculate capacity in mAh
        *capacity_mAh = ica/(2.048*resistor);
        return DS2438_OP_SUCCESS;
    }
    return DS2438_ERROR;
}



/*********************************************************************************************************
* Function name:        DS2438_StartVoltageConversion，DS2438_ReadVoltage，DS2438_HasVoltageData     ok
* Descriptions:         获取电压，直接调用DS2438_ReadVoltage(&voltage)，电压数据存在voltage
* input parameters:     ...
* output parameters:    ...
* Returned value:       ...
*********************************************************************************************************/

uint8_t DS2438_StartVoltageConversion(void)
{
		int j;
    // Reset sequence
    if (DS2438Rst())
    {
			//ID匹配
				//DS2438Rst();
				OneWire_WriteByte(MATCH_ROM);
				
				for(j=0;j<8;j++)
				{
					OneWire_WriteByte(now_readingID[j]);
				}
			//ID匹配
				OneWire_WriteByte(CONVERT_VOL);
				delay_ms(750);
        return DS2438_OP_SUCCESS;
    }
    return DS2438_DEV_NOT_FOUND;
}

uint8_t DS2438_ReadVoltage(float* voltage)
{
    //start voltage conversion
		
    if (DS2438_StartVoltageConversion())
    {
        while(DS2438_HasVoltageData());//wait until conversion is complete
        return DS2438_GetVoltageData(voltage);//get voltage
    }
    return DS2438_ERROR;
}

uint8_t DS2438_HasVoltageData(void)
{
    uint8_t page_data[9];
    if (DS2438_ReadPage(0x00, page_data))
    {
        //the DS2438 will output ?1? in the ADB = A/D Converter Busy Flag as
        //long as it is busy making a voltage measurement;
        //it will return a ?0? when the conversion is complete
        return (page_data[0] & 0x40);
    }
		delay_ms(750);
    return DS2438_DEV_NOT_FOUND;
}

uint8_t DS2438_GetVoltageData(float* mV_)
{
    uint8_t page_data[9];
		//memset(page_data, 0, sizeof(page_data));	
    if (DS2438_ReadPage(0x00, page_data))
    {
        //getting the 2  REGISTER byte:
        uint8_t volt_lsb = page_data[3];
        uint8_t volt_msb = page_data[4];
        //volt_msb only has 2 valid bits, rest is 0
        //moving the msb by 8 bits so the result is MSB+LSB
        //divide by 100 because the unit = 10 mV
        //resulting  is in V
        *mV_ = (((volt_msb & 0x3) << 8) | (volt_lsb))  / 100.0;
        return DS2438_OP_SUCCESS;
    }
    return DS2438_DEV_NOT_FOUND;
}


/*********************************************************************************************************
* Function name:        DS2438_GetCurrentData，DS2438_SelectInputSource，     ok
* Descriptions:         获取电压，直接调用DS2438_GetCurrentData(&current)，电流数据存在current
* input parameters:     ...
* output parameters:    ...
* Returned value:       ...
*********************************************************************************************************/
uint8_t DS2438_GetCurrentData(float* mA_current)
{
    uint8_t page_data[9];
		//float RESISTOR;
		float resistor;
    if (DS2438_ReadPage(0x00, page_data))
    {
        //getting the 2 Current REGISTER byte:
        uint8_t curr_lsb = page_data[5];
        uint8_t curr_msb = page_data[6];
        //curr_msb only has 2 valid bits, rest is sign
        //moving the msb by 8 bits so the result is MSB+LSB
        uint16_t data = (((curr_msb & 0x3) << 8) | (curr_lsb));
        //The sign (S) of the result, indicating charge or discharge,
        //resides in the most significant bit of the Current Register
        //discharge? - current negative?
        if ((curr_msb & ~0x3))
        {
            data *= -1;
        }
				if(now_reading == U3)
				{
					resistor = DS2438_SENSE_RESISTOR_U3;
				}
				if(now_reading == U2)
				{
					resistor = DS2438_SENSE_RESISTOR_U2;
				}
        *mA_current = ((data) / (4.096*resistor));

        return DS2438_OP_SUCCESS;
    }
    else
    {
        return DS2438_ERROR;
    }
}

uint8_t DS2438_SelectInputSource(uint8_t input_source)
{
    // Read page 0
    uint8_t page_data[9];
    if (DS2438_ReadPage_withoutID(0x00, page_data))
    {
        // set bit based on input source in first byte of page 0
        if (input_source == DS2438_INPUT_VOLTAGE_VDD)
        {
            // set bit
            page_data[0] = page_data[0] | (0x08);
        }
        else if (input_source == DS2438_INPUT_VOLTAGE_VAD)
        {
            // clear bit
            page_data[0] = page_data[0] & (0xF7);
        }
        else
        {
            return DS2438_BAD_PARAM;
        }
    }
    // write page 0
    return DS2438_WritePage_withoutID(0x00, page_data);
}


/*********************************************************************************************************
* Function name:        DS2438_ReadTemperature，DS2438_StartTemperatureConversion，DS2438_HasTemperatureData，DS2438_GetTemperatureData     ok
* Descriptions:         获取电压，直接调用DS2438_ReadTemperature(&temperature)，温度数据存在temperature
* input parameters:     ...
* output parameters:    ...
* Returned value:       ...
*********************************************************************************************************/
uint8_t DS2438_ReadTemperature(float* temperature)
{
    //start temperature conversion
    if (DS2438_StartTemperatureConversion())
    {
        while(DS2438_HasTemperatureData());//wait until conversion is complete
        return DS2438_GetTemperatureData(temperature);//get voltage
    }
    return DS2438_ERROR;
}

uint8_t DS2438_StartTemperatureConversion(void)
{
		int j;
		
    // Reset sequence
    if (DS2438Rst())
    {
        // Skip ROM and issue temperature conversion command
        //OneWire_WriteByte(SKIP_ROM);
        OneWire_WriteByte(CONVERT_TEMP);
			
				//ID匹配
				DS2438Rst();
				OneWire_WriteByte(MATCH_ROM);
				for(j=0;j<8;j++)
				{
					OneWire_WriteByte(now_readingID[j]);
				}

				//ID匹配
				OneWire_WriteByte(CONVERT_TEMP);
				delay_ms(750);
        return DS2438_OP_SUCCESS;
    }
    return DS2438_DEV_NOT_FOUND;
}


uint8_t DS2438_HasTemperatureData(void)
{
    uint8_t page_data[9];
    if (DS2438_ReadPage(0x00, page_data))
    {
        //the DS2438 will output ?1? in TB = Temperature Busy Flag bit as
        //long as it is busy making a temperature measurement;
        //it will return a ?0? when the conversion is complete
        return (page_data[0] & (0x01 << 4));
    }
    return DS2438_DEV_NOT_FOUND;
}

uint8_t DS2438_GetTemperatureData(float* temperature)
{
    // Read nine bytes
    uint8_t page_data[9];
    if (DS2438_ReadPage(0x00, page_data))
    {
        //getting the 2 temperature REGISTER byte:
        uint8_t temp_lsb = page_data[1];
        uint8_t temp_msb = page_data[2];
        //temperature positive?
        if(!(temp_msb & 0x80)) {
            //msb are whole numbers
            *temperature = temp_msb;
            //there is a 0.03125 LSb; bit the 3 LSBs are 0
            *temperature += ((temp_lsb >> 3) * 0.03125);
        }
        //temperature negative?
        else
        {
            //msb are whole numbers
            *temperature = temp_msb;
            //there is a 0.03125 LSb; bit the 3 LSBs are 0
            *temperature += ((temp_lsb >> 3) * 0.03125);
            *temperature *= -1;
        }
        return DS2438_OP_SUCCESS;
    }
        return DS2438_ERROR;
}






/*********************************************************************************************************
* Function name:        setup_GPIO					ok
* Descriptions:         GPIO重新配置函数
* input parameters:     z，y选端口，x非零开漏输出，为零输入
* output parameters:    无
* Returned value:       无
*********************************************************************************************************/
void setup_GPIO(GPIO_TypeDef* z, uint16_t y, int x) //z，y选端口，x非零开漏输出，为零输入
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 根据传入的端口号使能对应的 GPIO 时钟
    if (z == GPIOA) {
        __HAL_RCC_GPIOA_CLK_ENABLE();
    } else if (z == GPIOB) {
        __HAL_RCC_GPIOB_CLK_ENABLE();
    } else if (z == GPIOC) {
        __HAL_RCC_GPIOC_CLK_ENABLE();
    } else if (z == GPIOD) {
        __HAL_RCC_GPIOD_CLK_ENABLE();
    } // ... 以此类推，根据你的 MCU 支持的 GPIO 端口添加更多的条件分支

    // 根据 x 的值设置 GPIO 引脚的方向
    GPIO_InitStruct.Pin = y;
    if (x) {
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD; // 开漏输出
    } else {
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT; // 输入模式
    }
    GPIO_InitStruct.Pull = GPIO_NOPULL; // 不使用上拉或下拉
    HAL_GPIO_Init(z, &GPIO_InitStruct);
}
/*********************************************************************************************************
* Function name:        set_GPIO_State			ok
* Descriptions:         GPIO重置位函数
* input parameters:     z，y选端口，x非零设置高电平，为零设置低电平
* output parameters:    无
* Returned value:       无
*********************************************************************************************************/
void set_GPIO_State(GPIO_TypeDef* z, uint16_t y, int x) //z，y选端口，x非零设置高电平，为零设置低电平
{
    if (x) {
        HAL_GPIO_WritePin(z,y,GPIO_PIN_SET);// 如果 x 为真（非零），设置引脚为高电平
    } else {
        HAL_GPIO_WritePin(z,y,GPIO_PIN_RESET); // 如果 x 为假（零），设置引脚为低电平
    }
}



/*********************************************************************************************************
* Function 
*********************************************************************************************************/

/*********************************************************************************************************
* Function name:        uart_put_page_content					ok
* Descriptions:         输出ds2438rom里1-7page内容
* input parameters:     page名，page维度
* output parameters:    无
* Returned value:       无
*********************************************************************************************************/
void uart_put_page_content(uint8_t* page_data, uint8_t page_number)
{
    char msg_1[50];
    sprintf(msg_1, "Page %d content (MSB to LSB): %d %d %d %d %d %d %d %d", page_number, page_data[0], page_data[1],
            page_data[2], page_data[3],
            page_data[4], page_data[5],
            page_data[6], page_data[7]);
    uart_put_string_newline(msg_1);
}

/*********************************************************************************************************
* Function name:        uart_put_char，uart_put_string             ok
* Descriptions:         串口打印函数
* input parameters:     ...
* output parameters:    ...
* Returned value:       ...
*********************************************************************************************************/
void uart_put_char(char tkj)
{
    while (!(USART1->ISR & (1UL << 7))); // 等待直到上一个数据发送完成，TXE位是第7位
    USART1->TDR = (uint16_t)tkj;      // 将数据写入传输数据寄存器
}

void uart_put_string(char *string)
{
    while (*string) {
        uart_put_char(*string++);
    }
}

void uart_put_string_newline(char *string)
{
    while (*string) {
        uart_put_char(*string++);
    }
    uart_put_char('\r');
    uart_put_char('\n');
}









/*********************************************************************************************************
* ID match还没有测试
*********************************************************************************************************/






/*********************************************************************************************************
* Function name:        OWSearch             ok
* Descriptions:         单总线设备id搜索函数，用于ds2438，不会记录重复的id，id记录到newAddr，用于被DS2438_GETROMID函数调用
* input parameters:     ...
* output parameters:    ...
* Returned value:       ...
*********************************************************************************************************/
int OWSearch(unsigned char *newAddr) {
    int id_bit_number;  // 当前的位编号，从1开始
    int last_zero, rom_byte_number, search_result;
    int id_bit, cmp_id_bit;  // 读取的位和它的补码
    unsigned char rom_byte_mask, search_direction;
    int alreadyFound = FALSE;

    // 初始化搜索算法的变量
    id_bit_number = 1;
    last_zero = 0;
    rom_byte_number = 0;
    rom_byte_mask = 1;
    search_result = TRUE;

    // 1-Wire复位，准备发送搜索命令
    if (!DS2438Rst()) {
        // 如果没有设备响应，重置搜索参数并返回SEARCH_FAILURE
        LastDiscrepancy = 0;
        LastDeviceFlag = FALSE;
        LastFamilyDiscrepancy = 0;
        return SEARCH_FAILURE;
    }
    // 发出搜索ROM命令
    OneWire_WriteByte(0xF0);  // 发送搜索ROM命令

    // 执行搜索循环，直到遍历所有ROM字节0-7
    do {
        // 读取一个位和它的补码
        id_bit = OneWire_ReadBit();
        cmp_id_bit = OneWire_ReadBit();

        // 如果1-Wire上没有设备响应，跳出循环
        if ((id_bit == 1) && (cmp_id_bit == 1)) {
            search_result = FALSE;
            break;
        } else {
            // 如果所有连接的设备都有相同的位值（0或1）
            if (id_bit != cmp_id_bit)
                search_direction = id_bit;
            else {
                // 如果这个差异在上次next之前
                if (id_bit_number < LastDiscrepancy)
                    search_direction = (newAddr[rom_byte_number] & rom_byte_mask) ? 1 : 0;
                else
                    search_direction = (id_bit_number == LastDiscrepancy);

                // 如果选择了0，则记录LastZero的位置
                if (search_direction == 0) {
                    last_zero = id_bit_number;
                    if (last_zero < 9)
                        LastFamilyDiscrepancy = last_zero;
                }
            }

            // 设置或清除ROM字节rom_byte_number中的位
            if (search_direction == 1)
                newAddr[rom_byte_number] |= rom_byte_mask;
            else
                newAddr[rom_byte_number] &= ~rom_byte_mask;

            // 写入搜索方向位
            OneWire_WriteBit(search_direction);

            // 增加位编号并移动位掩码
            id_bit_number++;
            rom_byte_mask <<= 1;

            // 如果掩码为0，则转到新的ROM字节并重置掩码
            if (rom_byte_mask == 0) {
                rom_byte_number++;
                rom_byte_mask = 1;
            }
        }
    } while (rom_byte_number < ROM_SIZE);

    // 如果找到设备，检查是否已经存储过该ID
    if (search_result) {
        // 检查是否已经找到过这个ID
        for (int i = 0; i < foundIDCount; i++) {
            if (memcmp(foundIDs[i], newAddr, ROM_SIZE) == 0) {
                alreadyFound = TRUE;
                break;
            }
        }
        // 如果没有找到过，存储这个ID
        if (!alreadyFound) {
            memcpy(foundIDs[foundIDCount], newAddr, ROM_SIZE);
            foundIDCount++;
        }
        LastDiscrepancy = last_zero;
    } else {
        // 如果没有找到设备，重置LastDiscrepancy
        LastDiscrepancy = 0;
    }
		if (foundIDCount >= 2 && foundIDs[0][0] == 0x00 && foundIDs[1][0] == 0x00) 
			{
						searchfailed_flag = 1;
            // 如果都是0x00，则跳出函数
            return SEARCH_FAILURE; // 假设您定义了一个这样的返回值
			}
    // 如果已经找到两个设备，停止搜索
    if (foundIDCount == 2) return SEARCH_COMPLETE;

    return search_result ? SEARCH_SUCCESS : SEARCH_FAILURE;
}


int OWSearch_OnlyOne(unsigned char *newAddr) 
{
    int id_bit_number;  // 当前的位编号，从1开始
    int last_zero, rom_byte_number;
    int id_bit, cmp_id_bit;  // 读取的位和它的补码
    unsigned char rom_byte_mask, search_direction;
    int alreadyFound = FALSE;

    // 初始化搜索算法的变量
    id_bit_number = 1;
    last_zero = 0;
    rom_byte_number = 0;
    rom_byte_mask = 1;

    // 1-Wire复位，准备发送搜索命令
    if (!DS2438Rst()) {
        // 如果没有设备响应，重置搜索参数并返回SEARCH_FAILURE
        return SEARCH_FAILURE;
    }
    // 发出搜索ROM命令
    OneWire_WriteByte(0xF0);  // 发送搜索ROM命令

    // 执行搜索循环，直到遍历所有ROM字节0-7
    do {
        // 读取一个位和它的补码
        id_bit = OneWire_ReadBit();
        cmp_id_bit = OneWire_ReadBit();

        // 如果1-Wire上没有设备响应，跳出循环
        if ((id_bit == 1) && (cmp_id_bit == 1)) {
            return SEARCH_FAILURE;
        } else {
            // 如果所有连接的设备都有相同的位值（0或1）
            if (id_bit != cmp_id_bit)
                search_direction = id_bit;
            else {
                // 如果这个差异在上次next之前
                if (id_bit_number < LastDiscrepancy)
                    search_direction = (newAddr[rom_byte_number] & rom_byte_mask) ? 1 : 0;
                else
                    search_direction = (id_bit_number == LastDiscrepancy);

                // 如果选择了0，则记录LastZero的位置
                if (search_direction == 0) {
                    last_zero = id_bit_number;
                }
            }

            // 设置或清除ROM字节rom_byte_number中的位
            if (search_direction == 1)
                newAddr[rom_byte_number] |= rom_byte_mask;
            else
                newAddr[rom_byte_number] &= ~rom_byte_mask;

            // 写入搜索方向位
            OneWire_WriteBit(search_direction);

            // 增加位编号并移动位掩码
            id_bit_number++;
            rom_byte_mask <<= 1;

            // 如果掩码为0，则转到新的ROM字节并重置掩码
            if (rom_byte_mask == 0) {
                rom_byte_number++;
                rom_byte_mask = 1;
            }
        }
    } while (rom_byte_number < ROM_SIZE);

    // 检查是否已经找到过这个ID
    for (int i = 0; i < foundIDCount; i++) {
        if (memcmp(foundIDs[i], newAddr, ROM_SIZE) == 0) {
            alreadyFound = TRUE;
            break;
        }
    }
    // 如果没有找到过，存储这个ID
    if (!alreadyFound) {
        memcpy(foundIDs[foundIDCount], newAddr, ROM_SIZE);
        foundIDCount++;
    }

    return SEARCH_SUCCESS;
}







/*********************************************************************************************************
* Function name:        DS2438_GETROMID             ok
* Descriptions:         检测搜索的设备个数，并打印OWSearch函数搜索到的id
* input parameters:     ...
* output parameters:    ...
* Returned value:       ...
*********************************************************************************************************/
void DS2438_GETROMID(void) //ok
{
    int searchResult;
    int searchAttempts = 0; // 搜索尝试次数
		
		
    const int maxSearchAttempts = 10; // 最大搜索尝试次数

    do {
        // 调用OWSearch函数搜索设备
        searchResult = OWSearch(deviceID);

        // 根据返回值处理结果
        switch (searchResult) {
            case SEARCH_SUCCESS:
                break;
            case SEARCH_FAILURE:
                printf("No device found in this search iteration.\n");
                break;
            case SEARCH_COMPLETE:
                printf("Search complete. All devices found.\n");
                break;
            default:
                printf("Unknown error occurred.\n");
                break;
        }

        // 如果已经找到所有设备，或者搜索失败，则增加搜索尝试次数
        if (searchResult != SEARCH_COMPLETE) {
            searchAttempts++;
        }

        // 如果达到最大搜索尝试次数，跳出循环
        if (searchAttempts >= maxSearchAttempts) {
            printf("Not all devices found after %d attempts.\n", maxSearchAttempts);
            break;
        }

    } while (foundIDCount < 2 && searchResult != SEARCH_COMPLETE);
		 if (foundIDCount >= 2 && foundIDs[0][0] == 0x00 && foundIDs[1][0] == 0x00) 
			 {
				 searchfailed_flag = 1;
            // 如果都是0x00，则跳出函数
            return; // 返回
        }
    // 如果没有找到任何设备，输出"Device not found"
    if (foundIDCount == 0) {
        printf("Device not found.\n");
				searchfailed_flag = 1;
				return;
    }
		else if(foundIDCount == 1)
		{
			searchfailed_flag = 2;
			printf("Only one device found.\n");
			printf("Device  ID: ");
			for (int j = 0; j < ROM_SIZE; j++) {
					printf("%02X ", foundIDs[0][j]);
			}
			printf("\n");
			return;
		}			
		else if(foundIDCount == 2)
		{
        // 打印所有找到的设备ID
        printf("All found device IDs:\n");
				searchfailed_flag = 0;
				printf("Device %d ID: ", ReadingSensor+1);
				for (int j = 0; j < ROM_SIZE; j++) {
						printf("%02X ", foundIDs[ReadingSensor][j]);
				}
				printf("\n");
				
        printf("Device %d ID: ", ReadingSensor+2);
				for (int j = 0; j < ROM_SIZE; j++) {
						printf("%02X ", foundIDs[ReadingSensor+1][j]);
				}
				printf("\n");
				return;
    }
}


void DS2438_GETROMID_OnlyOne(void) //ok
{
    int searchResult;
    int searchAttempts = 0; // 搜索尝试次数
		
		
    const int maxSearchAttempts = 10; // 最大搜索尝试次数

    do {
        // 调用OWSearch函数搜索设备
        searchResult = OWSearch_OnlyOne(deviceID);

        // 根据返回值处理结果
        switch (searchResult) {
            case SEARCH_SUCCESS:
                break;
            case SEARCH_FAILURE:
                printf("No device found in this search iteration.\n");
                break;
            default:
                printf("Unknown error occurred.\n");
                break;
        }

        // 如果搜索失败，则增加搜索尝试次数
        if (searchResult == SEARCH_FAILURE) {
            searchAttempts++;
        }

        // 如果达到最大搜索尝试次数，跳出循环
        if (searchAttempts >= maxSearchAttempts) {
            printf("Device not found after %d attempts.\n", maxSearchAttempts);
            searchfailed_flag = 1;
            return;
        }

    } while (searchResult != SEARCH_SUCCESS);
    
    // 打印找到的设备ID
    if (foundIDCount == 1) {
        searchfailed_flag = 2;
        printf("Device ID: ");
        for (int j = 0; j < ROM_SIZE; j++) {
            printf("%02X ", foundIDs[0][j]);
        }
        printf("\n");
						
						memcpy(U3ID, foundIDs[0], 8);
    } else {
        printf("Unexpected foundIDCount value: %d\n", foundIDCount);
    }
}



































/*********************************************************************************************************
* Function name:        Identify_chip             ok
* Descriptions:         自动判断ds2438芯片所在的位置
* input parameters:     ...
* output parameters:    ...
* Returned value:       ...
*********************************************************************************************************/
int Identify_chip(void)
{
	int t = 0;
	int flag = 0;
	t = ReadingSensor;
	memcpy(now_readingID, foundIDs[ReadingSensor], ROM_SIZE);
	
	DS2438_ReadVoltage(&voltage);
	delay_ms(100);
	memset(now_readingID, 0, ROM_SIZE);
	if(t == 0)//把电压存起来，区别u2u3
	{
		
		temp_vol1=(int)(voltage * 10) / 10.0;//只保留小数点后一位比较
	}
	else if(t == 1)
	{
		temp_vol2=(int)(voltage * 10) / 10.0;
		flag = 1;
	}
	if(flag == 1)
	{
		if(temp_vol1 > temp_vol2)
		{
			memcpy(U3ID, foundIDs[0], ROM_SIZE);
			memcpy(U2ID, foundIDs[1], ROM_SIZE);
			
			printf("Device 1 is U3;Device 2 is U2\n");
			printf("U3 ID: ");
			for (int j = 0; j < ROM_SIZE; j++) 
			{
				printf("%02X ", U3ID[j]);
			}
			printf("\n");
			
			printf("U2 ID: ");
			for (int j = 0; j < ROM_SIZE; j++) 
			{
				printf("%02X ", U2ID[j]);
			}
			printf("\n");
			temp_vol1 = 0;
			temp_vol2 = 0;
			return 1;
		}
		else if(temp_vol2 > temp_vol1)
		{
			memcpy(U3ID, foundIDs[1], ROM_SIZE);
			memcpy(U2ID, foundIDs[0], ROM_SIZE);

			printf("Device 2 is U3;Device 1 is U2\n");
			printf("U3 ID: ");
			for (int j = 0; j < ROM_SIZE; j++) 
			{
				printf("%02X ",  U3ID[j]);
			}
			printf("\n");
			
			printf("U2 ID: ");
			for (int j = 0; j < ROM_SIZE; j++) 
			{
				printf("%02X ",  U2ID[j]);
			}
			printf("\n");
			temp_vol1 = 0;
			temp_vol2 = 0;
			return 1;
		}
		else
		{
			printf("未接入负载\n");
			temp_vol1 = 0;
			temp_vol2 = 0;
			return 0;
		}
	}
	return 1;
}

/*********************************************************************************************************
* Function name:        ConvAll_2；Onewire_Conv             ok
* Descriptions:         打印传感器数据
* input parameters:     ...
* output parameters:    ...
* Returned value:       ...
*********************************************************************************************************/

void ConvAll_2(void)
{	
	
	if(now_reading == U2)
	{
		memcpy(now_readingID, U2ID, ROM_SIZE);
		
		
	}
	else if(now_reading == U3)
	{
		memcpy(now_readingID, U3ID, ROM_SIZE);
		
	}
	
	if (DS2438_ReadVoltage(&voltage)) {
			//memset(msg, 0, sizeof(msg));
			sprintf(msg, "V: %f", (voltage*6));
			uart_put_string_newline(msg);
			delay_ms(100);

	} else {
			uart_put_string_newline("Could not read voltage");
			delay_ms(100);
	}
	if (DS2438_GetCurrentData(&current)) {
			if(current >  100000)
			{
				current  = 0;
			}
			sprintf(msg, "mA: %.8f", current);

			uart_put_string_newline(msg);
			delay_ms(100);
	} else {
			uart_put_string_newline("Could not read current");
			delay_ms(100);
	}
	if (DS2438_GetCapacity_mAh(&capacity))
	{
			sprintf(msg, "Remaining Capacity in mAh: %.8f", capacity);
			uart_put_string_newline(msg);
			delay_ms(100);
	}
	else
	{
			uart_put_string_newline("Could not read current");
			delay_ms(100);
	}
	if (DS2438_ReadTemperature(&temperature))
	{
			sprintf(msg, "Temperature: %.8f 度", temperature);
			uart_put_string_newline(msg);
			delay_ms(100);
	}
	else
	{
			uart_put_string_newline("Could not read temperature");
			delay_ms(100);
	}


		DS2438Rst();
		delay_us(480);
	uart_put_string_newline("");
	uart_put_string_newline("Pagedata (00h-06h):");
	//printing all the content from the pages
	for (uint8_t page = 0; page < 7; page++)
	{
			uint8_t page_data[9];
			DS2438_ReadPage(page, page_data);
			uart_put_page_content(page_data, page);
	}
	delay_ms(1000);
}

int Onewire_flag = 0;

void Onewire_Conv(void)
{
	
	printf("\r\nStart getting data for Onewire_%d\r\n",Onewire_flag);
	ReadingSensor = 0;
	DS2438_GETROMID();
	
	if(searchfailed_flag == 1)//没有
	{
		goto position1;
	}
	else if(searchfailed_flag == 2)//只找到1个
	{
		goto position1;

	}
	
	else if(searchfailed_flag == 0)//两个都找到
	{
		DS2438Rst();
		for(ReadingSensor = 0;ReadingSensor < 2 ; ReadingSensor++)
		{
			if(Identify_chip() == 0)
			{
				goto position1;
			}
		}
			printf("现在获取U3数据\n");
			now_reading = U3;
			ConvAll_2();
			DS2438Rst();
			printf("现在获取U2数据\n");
			now_reading = U2;
			ConvAll_2();
			DS2438Rst();
		
	}
	
	
	
	
	
		position1:
		now_reading = 0;
		memset(now_readingID, 0, ROM_SIZE);
		memset(U2ID, 0, ROM_SIZE);
		memset(U3ID, 0, ROM_SIZE);
		memset(foundIDs, 0, sizeof(foundIDs));
		foundIDCount = 0;
		Onewire_flag = 0;
		delay_ms(1000);	
}








void Onewire_Conv_OnlyOne(void)
{
	
	printf("\r\nStart getting data for Onewire_%d\r\n",Onewire_flag);
	ReadingSensor = 0;
	DS2438_GETROMID_OnlyOne();
	
	if(searchfailed_flag == 1)//没有
	{
		goto position2;
	}
	else if(searchfailed_flag == 2)//只找到1个
	{
		printf("ok");
		printf("现在获取U3数据\n");
		now_reading = U3;
		ConvAll_2();
		DS2438Rst();
	}

		position2:
		now_reading = 0;
		memset(now_readingID, 0, ROM_SIZE);
		memset(U2ID, 0, ROM_SIZE);
		memset(U3ID, 0, ROM_SIZE);
		memset(foundIDs, 0, sizeof(foundIDs));
		foundIDCount = 0;
		Onewire_flag = 0;
		delay_ms(1000);	
}





















