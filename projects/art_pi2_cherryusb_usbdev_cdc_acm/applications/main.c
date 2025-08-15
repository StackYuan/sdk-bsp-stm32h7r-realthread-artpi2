/*
 * Copyright (c) 2006-2025, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-09-02     RT-Thread    first version
 */

#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"
#include "usbd_core.h"

int main(void)
{
    extern void msc_ram_init(uint8_t busid, uintptr_t reg_base);
    rt_thread_mdelay(3000);
    msc_ram_init(0, USB_OTG_HS_PERIPH_BASE);

    while(1)
    {
//        extern void cdc_acm_data_send_with_dtr_test(uint8_t busid);
//        cdc_acm_data_send_with_dtr_test(0);
        rt_thread_mdelay(500);
    }
    return RT_EOK;
}

#include "stm32h7rsxx.h"
static int vtor_config(void)
{
    /* Vector Table Relocation in Internal XSPI2_BASE */
    SCB->VTOR = XSPI2_BASE;
    return 0;
}
INIT_BOARD_EXPORT(vtor_config);


/* 假设块设备名为 "sd0"（如 SD 卡设备） */
#define BLOCK_DEVICE_NAME "sd"
#define BLOCK_SIZE 512 /* 假设块大小为 512 字节 */
#define BUFFER_SIZE (4 * BLOCK_SIZE) /* 读写 4 个块 */

/* 示例函数：块设备读写测试 */
static void block_device_test(void)
{
    rt_device_t blk_dev;
    rt_err_t ret;
    rt_uint8_t *write_buffer;
    rt_uint8_t *read_buffer;
    rt_uint32_t block_addr = 0; /* 起始块地址 */
    rt_uint32_t block_count = 4; /* 操作的块数 */

    /* 1. 查找块设备 */
    blk_dev = rt_device_find(BLOCK_DEVICE_NAME);
    if (blk_dev == RT_NULL)
    {
        rt_kprintf("Failed to find block device: %s\n", BLOCK_DEVICE_NAME);
        return;
    }

    /* 2. 初始化块设备 */
    ret = rt_device_open(blk_dev, RT_DEVICE_OFLAG_RDWR);
    if (ret != RT_EOK)
    {
        rt_kprintf("Failed to open block device: %d\n", ret);
        return;
    }

    /* 3. 分配读写缓冲区 */
    write_buffer = rt_malloc(BUFFER_SIZE);
    read_buffer = rt_malloc(BUFFER_SIZE);
    if (write_buffer == RT_NULL || read_buffer == RT_NULL)
    {
        rt_kprintf("Failed to allocate memory for buffers\n");
        rt_device_close(blk_dev);
        rt_free(write_buffer);
        rt_free(read_buffer);
        return;
    }

    /* 4. 填充写缓冲区（示例数据） */
    memset(write_buffer, 0xAA, BUFFER_SIZE); /* 用 0xAA 填充 */
    rt_kprintf("Write buffer prepared with 0xAA\n");

    /* 5. 写入数据到块设备 */
    ret = rt_device_write(blk_dev, block_addr, write_buffer, block_count);
    if (ret != block_count)
    {
        rt_kprintf("Failed to write to block device: %d\n", ret);
        goto cleanup;
    }
    rt_kprintf("Successfully wrote %d blocks to %s at address %d\n", block_count, BLOCK_DEVICE_NAME, block_addr);

    /* 6. 清空读缓冲区 */
    memset(read_buffer, 0x00, BUFFER_SIZE);

    /* 7. 从块设备读取数据 */
    ret = rt_device_read(blk_dev, block_addr, read_buffer, block_count);
    if (ret != block_count)
    {
        rt_kprintf("Failed to read from block device: %d\n", ret);
        goto cleanup;
    }
    rt_kprintf("Successfully read %d blocks from %s at address %d\n", block_count, BLOCK_DEVICE_NAME, block_addr);

    /* 8. 验证读取的数据 */
    if (memcmp(write_buffer, read_buffer, BUFFER_SIZE) == 0)
    {
        rt_kprintf("Data verification successful: read data matches written data\n");
    }
    else
    {
        rt_kprintf("Data verification failed: read data does not match\n");
    }

    /* 9. 清理资源 */
cleanup:
    rt_free(write_buffer);
    rt_free(read_buffer);
    rt_device_close(blk_dev);
}
MSH_CMD_EXPORT(block_device_test,block_device_test)
