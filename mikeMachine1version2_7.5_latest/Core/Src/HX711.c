#include "HX711.h"



unsigned long HX711_GetData(void)
{
		unsigned long Count;
		unsigned char i;
	  uint32_t timeout = 0;
		static unsigned long last_valid_count = 0; // 【新增】保存上一次的有效值，防止突变
	
	
		HX711_SCK_L;
	  delay_us(1);
		Count=0;
		while(HX711_DOUT)
    {
        timeout++;
        delay_us(1);
        if(timeout > 50000) 
        {
            // 超时说明称重模块无响应（断线、损坏等）
            // 如果你在 main.c 有系统级报警，这里可以激活它：
            // sysErrorAlarm = 1; 
            
            return last_valid_count; // 返回上次的有效值，防止因返回 0 导致重量突跳、触发异常推粉
        }
    }
		for (i=0;i<24;i++)
	 {
				HX711_SCK_H;
				delay_us(1);
				Count=Count<<1;
				HX711_SCK_L;
				delay_us(1);
				if(HX711_DOUT) Count++;
		}
		HX711_SCK_H;
		delay_us(1);
		
		Count=Count^0x800000;//最高位取反，其他位不变
	                      //在HX71芯片中，count是一个32位的有符号整数，用于存储称重传感器的读数。
	                      //当count的最高位为1时，表示读数为负数，而HX711芯片不支持负数的读数。
	                      //因此，为了将负数转换为正数，需要将count的最高位取反，即将count与0x800000进行异或操作。
                          //具体来说，0x800000的二进制表示为100000000000000000000000，与count进行异或操作后，
	                      //可以将count的最高位从1变为0，从而得到对应的正数读数。
		HX711_SCK_L;
		delay_us(1);
		last_valid_count = Count; // 更新有效值
		return(Count);
}
 

void delay_us(uint32_t us)
{
    uint32_t start_tick = DWT->CYCCNT;          // 记录当前计数值
    uint32_t target_ticks = us * 72; // 计算目标经过的tick数
    
    while ((DWT->CYCCNT - start_tick) < target_ticks); // 阻塞等待
}
