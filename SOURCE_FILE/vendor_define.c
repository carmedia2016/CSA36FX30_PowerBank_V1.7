
#include "global_define.h"

const vdm_attention_data_t vdm_attention_data[25] = {
	//命令		长度	数据
	{0x00000000,1,		0x20000006},//
	{0x00000001,1,		0x03100006},
	{0x00000004,1,		0x00090200},//
	{0x00000005,1,		0x00080200},
	{0x00000008,1,		0x01180030},//
	{0x0000000B,4,		0x37303130,0x39363030,0x00000000,0x00000000},
	{0x0000000C,1,		0x02100050},//
	{0x00000010,1,		0x03100060},//
	{0x00000014,1,		0x04180070},//
	{0x00000018,1,		0x05100090},//
	{0x0000001C,1,		0x061000A0},//
	{0x00000020,1,		0x071000B0},//
	{0x00000024,1,		0x081000C0},//
	{0x00000030,5,		0x5F4B4244,0x535F4250,0x30303450,0x30303030,0x00000031},//序列号//
	{0x00000044,1,		0x00000000},//
	{0x00000050,4,		0x5F4B4244,0x005F4250,0x00000000,0x00000000},//制造商//
	{0x00000070,5,		0x65707553,0x726F5072,0x00342074,0x00000000,0x00000000},//名称//
	{0x00000084,1,		0x00000000},//
	{0x00000090,4,		0x30317830,0x00003430,0x00000000,0x00000000},//ID//
	{0x000000B0,4,		0x30323032,0x39323630,0x00000000,0x00000000},//
	{0x000000C0,4,		0x00302E31,0x00000000,0x00000000,0x00000000},//硬件版本//
	{0x10000000,1,		0x00000000},//
	{0x10000004,1,		0x00000200},//
	{0x20000000,1,		0x00000003},//
	{0x20000004,1,		0x00120200},//
};

//苹果系列号处理
void vendor_define_callback(TypeOf_PD * h_pd,Rx_Head_t * h_rx_head,uint8_t * rcv_array){
	if(h_rx_head->RCV_DATR)
		return;//对方为DFP不处理
	if((rcv_array[1]&0x80)==0)
		return;//unstructed vdm信息不处理
	switch(rcv_array[0]&0x1F){
		case DISCOVER_IDENTITY_CMD:
			if((rcv_array[0]&0xC0) == 0x40){//ACK
				h_pd->B_SenderResponse_Judge_En = 0;
				h_pd->vdm_info_buffer.svid = rcv_array[4] + (rcv_array[5]<<8);
				h_pd->SendBuf[3] = 0xFF;
				h_pd->SendBuf[2] = 0x00;
				h_pd->SendBuf[1] = 0x80;
				h_pd->SendBuf[0] = 0x02;
				h_pd->PDFIFOCtrl_InitStructure.TXFIFO_CLR = ENABLE; 
				PD_FIFOCtrlInit (h_pd->Initial,&h_pd->PDFIFOCtrl_InitStructure);
				PD_ProtSendDataMsg(h_pd->Initial,SOP,Vendor_Def,1,(uint8_t*)h_pd->SendBuf);
			}
			break;
		case DISCOVER_SVIDS_CMD:
			if((rcv_array[0]&0xC0) == 0x40){//ACK
				h_pd->SendBuf[3] = h_pd->vdm_info_buffer.svid>>8;
				h_pd->SendBuf[2] = h_pd->vdm_info_buffer.svid&0xFF;
				h_pd->SendBuf[1] = 0x80;
				h_pd->SendBuf[0] = 0x03;
				h_pd->PDFIFOCtrl_InitStructure.TXFIFO_CLR = ENABLE; 
				PD_FIFOCtrlInit (h_pd->Initial,&h_pd->PDFIFOCtrl_InitStructure);
				PD_ProtSendDataMsg(h_pd->Initial,SOP,Vendor_Def,1,(uint8_t*)h_pd->SendBuf);
			}
			break;
		case DISCOVER_MODES_CMD:
			if((rcv_array[0]&0xC0) == 0x40){//ACK
				h_pd->SendBuf[3] = h_pd->vdm_info_buffer.svid>>8;
				h_pd->SendBuf[2] = h_pd->vdm_info_buffer.svid&0xFF;
				h_pd->SendBuf[1] = 0x81;
				h_pd->SendBuf[0] = 0x04;
				h_pd->PDFIFOCtrl_InitStructure.TXFIFO_CLR = ENABLE; 
				PD_FIFOCtrlInit (h_pd->Initial,&h_pd->PDFIFOCtrl_InitStructure);
				PD_ProtSendDataMsg(h_pd->Initial,SOP,Vendor_Def,1,(uint8_t*)h_pd->SendBuf);
			}
			break;
		case ENTER_MODE_CMD:
			if((rcv_array[0]&0xC0) == 0x40){//ACK
				h_pd->SendBuf[3] = h_pd->vdm_info_buffer.svid>>8;
				h_pd->SendBuf[2] = h_pd->vdm_info_buffer.svid&0xFF;
				h_pd->SendBuf[1] = 0x00;
				h_pd->SendBuf[0] = 0x05;
				h_pd->PDFIFOCtrl_InitStructure.TXFIFO_CLR = ENABLE; 
				PD_FIFOCtrlInit (h_pd->Initial,&h_pd->PDFIFOCtrl_InitStructure);
				PD_ProtSendDataMsg(h_pd->Initial,SOP,Vendor_Def,1,(uint8_t*)h_pd->SendBuf);
			}
			break;
		case EXIT_MODE_CMD:
			break;
		case ATTENTION_CMD:
			if((rcv_array[0]&0xC0) == 0x00){//REQ
				if(h_rx_head->RCV_LEN > 2){
					//分析接收包
					h_pd->vdm_info_buffer.command = rcv_array[8]+(rcv_array[9]<<16)+(rcv_array[10]<<16)+(rcv_array[11]<<24);
					//Untructured VDM Header
					h_pd->SendBuf[3] = h_pd->vdm_info_buffer.svid>>8;
					h_pd->SendBuf[2] = h_pd->vdm_info_buffer.svid&0xFF;
					h_pd->SendBuf[1] = rcv_array[5];
					h_pd->SendBuf[0] = rcv_array[4];
					
					//command respond
					h_pd->SendBuf[7] = 0x00;
					h_pd->SendBuf[6] = rcv_array[10];
					h_pd->SendBuf[5] = rcv_array[9];
					h_pd->SendBuf[4] = rcv_array[8];
					
					uint8_t main_index,sub_index;
					for(main_index=0;main_index<sizeof(vdm_attention_data)/sizeof(vdm_attention_data_t);main_index++){
						if(vdm_attention_data[main_index].command == rcv_array[8]+(rcv_array[9]<<16)+(rcv_array[10]<<16)+(rcv_array[11]<<24)){
							break;
						}
					}
					if(main_index >= sizeof(vdm_attention_data)/sizeof(vdm_attention_data_t))
						break;
					for(sub_index=0;sub_index<vdm_attention_data[main_index].length;sub_index++){
						h_pd->SendBuf[sub_index*4+8] = vdm_attention_data[main_index].data[sub_index]&0xFF;
						h_pd->SendBuf[sub_index*4+9] = (vdm_attention_data[main_index].data[sub_index]>>8)&0xFF;
						h_pd->SendBuf[sub_index*4+10] = (vdm_attention_data[main_index].data[sub_index]>>16)&0xFF;
						h_pd->SendBuf[sub_index*4+11] = (vdm_attention_data[main_index].data[sub_index]>>24)&0xFF;
					}

//					h_pd->SendBuf[sub_index*4+4] = 0;
//					h_pd->SendBuf[sub_index*4+5] = 0;
//					h_pd->SendBuf[sub_index*4+6] = 0;
//					h_pd->SendBuf[sub_index*4+7] = 0;
					
					h_pd->PDFIFOCtrl_InitStructure.TXFIFO_CLR = ENABLE; 
					PD_FIFOCtrlInit (h_pd->Initial,&h_pd->PDFIFOCtrl_InitStructure);
					PD_ProtSendDataMsg(h_pd->Initial,SOP,Vendor_Def,vdm_attention_data[main_index].length+2,(uint8_t*)h_pd->SendBuf);
				}else{
					h_pd->SendBuf[3] = h_pd->vdm_info_buffer.svid>>8;
					h_pd->SendBuf[2] = h_pd->vdm_info_buffer.svid&0xFF;
					h_pd->SendBuf[1] = rcv_array[5];
					h_pd->SendBuf[0] = rcv_array[4];
					
					h_pd->PDFIFOCtrl_InitStructure.TXFIFO_CLR = ENABLE; 
					PD_FIFOCtrlInit (h_pd->Initial,&h_pd->PDFIFOCtrl_InitStructure);
					PD_ProtSendDataMsg(h_pd->Initial,SOP,Vendor_Def,2,(uint8_t*)h_pd->SendBuf);
				}
			}
			break;
		default:
			break;									
	}								
}

