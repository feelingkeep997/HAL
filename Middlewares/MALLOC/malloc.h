/**
 ****************************************************************************************************
 * @file        malloc.c
 * @author      ����ԭ���Ŷ�(ALIENTEK)
 * @version     V1.0
 * @date        2022-04-20
 * @brief       �ڴ���� ����
 * @license     Copyright (c) 2020-2032, �������������ӿƼ����޹�˾
 ****************************************************************************************************
 * @attention
 *
 * ʵ��ƽ̨:����ԭ�� ������ F429������
 * ������Ƶ:www.yuanzige.com
 * ������̳:www.openedv.com
 * ��˾��ַ:www.alientek.com
 * �����ַ:openedv.taobao.com
 *
 * �޸�˵��
 * V1.0 20220420
 * ��һ�η���
 *
 ****************************************************************************************************
 */

#ifndef __MALLOC_H
#define __MALLOC_H

#include "./SYSTEM/sys/sys.h"

#ifndef NULL
#define NULL 0
#endif

/* ���������ڴ�� */
#define SRAMIN                  0                               /* �ڲ��ڴ�� */
#define SRAMCCM                 1                               /* CCM�ڴ��(�˲���SRAM����CPU���Է���!!!) */
#define SRAMEX                  2                               /* �ⲿ�ڴ��(SDRAM) */

/* �����ڴ����������,������SDRAM��ʱ�򣬱���ʹ��uint32_t���ͣ�������Զ����uint16_t���Խ�ʡ�ڴ�ռ�� */
#define MT_TYPE     uint32_t

#define SRAMBANK                1                               /* F103 only has internal SRAM */


/* mem1 - internal SRAM */
#define MEM1_BLOCK_SIZE         64
#define MEM1_MAX_SIZE           8 * 1024                       /* 8KB for malloc */
#define MEM1_ALLOC_TABLE_SIZE   MEM1_MAX_SIZE/MEM1_BLOCK_SIZE

/* mem2 - not used on F103 (no CCM) */
#define MEM2_BLOCK_SIZE         64
#define MEM2_MAX_SIZE           0
#define MEM2_ALLOC_TABLE_SIZE   0

/* mem3 - not used on F103 (no external SDRAM) */
#define MEM3_BLOCK_SIZE         64
#define MEM3_MAX_SIZE           0                              /* not used on F103 */
#define MEM3_ALLOC_TABLE_SIZE   0

/* �ڴ���������� */
struct _m_mallco_dev
{
    void (*init)(uint8_t);              /* ��ʼ�� */
    uint16_t (*perused)(uint8_t);       /* �ڴ�ʹ���� */
    uint8_t *membase[SRAMBANK];         /* �ڴ�� ����SRAMBANK��������ڴ� */
    uint32_t *memmap[SRAMBANK];         /* �ڴ����״̬�� */
    uint8_t  memrdy[SRAMBANK];          /* �ڴ�����Ƿ���� */
};

extern struct _m_mallco_dev mallco_dev; /* ��mallco.c���涨�� */

void my_mem_set(void *s, uint8_t c, uint32_t count);  /* �����ڴ� */
void my_mem_copy(void *des, void *src, uint32_t n);   /* �����ڴ� */
void my_mem_init(uint8_t memx);                       /* �ڴ������ʼ������(��/�ڲ�����) */
uint32_t my_mem_malloc(uint8_t memx, uint32_t size);  /* �ڴ����(�ڲ�����) */
uint8_t my_mem_free(uint8_t memx, uint32_t offset);   /* �ڴ��ͷ�(�ڲ�����) */
uint16_t my_mem_perused(uint8_t memx) ;               /* ����ڴ�ʹ����(��/�ڲ�����)  */

/* �û����ú��� */
void myfree(uint8_t memx, void *ptr);                   /* �ڴ��ͷ�(�ⲿ����) */
void *mymalloc(uint8_t memx, uint32_t size);            /* �ڴ����(�ⲿ����) */
void *myrealloc(uint8_t memx, void *ptr, uint32_t size);/* ���·����ڴ�(�ⲿ����) */

#endif







