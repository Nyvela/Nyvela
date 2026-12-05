section .rodata

global nvfs_blob_start
global nvfs_blob_end

nvfs_blob_start:
incbin NVFS_BIN
nvfs_blob_end:
