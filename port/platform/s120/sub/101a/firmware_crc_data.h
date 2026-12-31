/* THIS FILE IS GENERATED FROM dumps/PRIMARY_32M.BIN via chdk/tools/make-fw-crc.py */

const firmware_crc_block_t firmware_101a_crc32[] = {
    { (const char *)0xfc020000,   0x524120, 0x070c7369 }, // ROMCODE
    { (const char *)0xfc544348,    0x522d0, 0x4f7d5014 }, // omar_0, omar_1
    { (const char *)0xfc9fc7b0,   0x107c98, 0xd9b24f6c }, // zico_0, zico_1, zico_2
    { (const char *)0xfcbfd1e8,    0x498c4, 0xa41add25 }, // RAM data, RAM code
};

firmware_crc_sub_t firmware_crc_list[] = {
    { "GM1.01A", firmware_101a_crc32 },
};

const firmware_crc_desc_t firmware_crc_desc = {
    (const char *)0xfc14fc4d, // firmware_ver_ptr ("GM1.01A")
    firmware_crc_list,
    1, // sub_count
    4, // block_count
};
