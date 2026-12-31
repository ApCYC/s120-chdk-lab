/* S120 1.01a firmware CRC descriptor (Stage 3A minimal) */

const firmware_crc_block_t firmware_101a_crc32[] = {
    { (const char *)0xfc020000, 0x0, 0x0 },
};

firmware_crc_sub_t firmware_crc_list[] = {
    { "GM1.01A", firmware_101a_crc32 },
};

const firmware_crc_desc_t firmware_crc_desc = {
    (const char *)0xfc14fc4d, // firmware_ver_ptr ("GM1.01A")
    firmware_crc_list,
    1, // sub_count
    0, // block_count (skip ROM CRC check in Stage 3A)
};
