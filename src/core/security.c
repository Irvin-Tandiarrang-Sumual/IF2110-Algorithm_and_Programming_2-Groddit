#include <stdio.h>
#include <stdlib.h>
#include "../adt/adt-string.h"
#include "../adt/security.h"

// hashing

unsigned long long hashPassword(const char *password) {
    unsigned long long hash = 5381;
    int c;

    while ((c = (unsigned char)*password++)) {
        hash = ((hash << 5) + hash) + (unsigned long long)c;
    }

    return hash;
}

void hashPasswordToString(const char *password, char* hasil, int ukuranHasil) {
    unsigned long long h = hashPassword(password);
    snprintf(hasil, ukuranHasil, "%llu", h);
}

boolean verifyPassword(const char *input, const char *simpanan, boolean enableHashing) {
    if (!enableHashing) {
        return string_strcmp((char*)input, (char*)simpanan) == 0;
    } 
    else {
        char buffer[64];
        hashPasswordToString(input, buffer, sizeof(buffer));
        return string_strcmp(buffer, (char*)simpanan) == 0;
    }
}

// enkripsi

void xorCipherBuffer(char *buffer, long len) {
    if (!buffer) {
        return;
    }
    for (long i = 0 ; i < len ; i++) {
        buffer[i] ^=  keyEnkripsi;
    }
}

void xorCipherString(char *string) {
    if (!string) {
        return;
    }
    while (*string != '\0') {
        *string ^= keyEnkripsi;
        string++;
    }
}

static char *bacaFile(const char* path, long *hasilLen) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;

    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return NULL;
    }

    long ukuran = ftell(f);
    if (ukuran < 0) {
        fclose(f);
        return NULL;
    }

    rewind(f);

    char *buf = (char *)malloc((long)ukuran);
    if (!buf) {
        fclose(f);
        return NULL;
    }

    long read = fread(buf, 1, (long)ukuran, f);
    fclose(f);

    if (read != (long)ukuran) {
        free(buf);
        return NULL;
    }

    *hasilLen = (long)ukuran;
    return buf;
}

static boolean writeFile(const char* path, const char* konten, long size) {
    FILE *f = fopen(path, "wb");
    if (!f) {
        return false;
    }

    long ukuranDitulis = fwrite(konten, 1, size, f);
    fclose(f);

    return (ukuranDitulis == size);
}

boolean enkripsiFile(char* path) {
    long len = 0;
    char *buffer = bacaFile(path, &len);
    if (!buffer) {
        return false;
    }
    xorCipherBuffer(buffer, len);

    boolean berhasil = writeFile(path, buffer, len);
    free(buffer);
    return berhasil;
}

boolean dekripsiFile(char* path) {
    return enkripsiFile(path);
}

// control

void initSecurity() {
    hashingEnabled = false;
    encryptEnabled = false;
}

boolean loadSecurityMetadata(const char* folder) {
    char path[256];
    snprintf(path, sizeof(path), "config/%s/security.cfg", folder);

    FILE *f = fopen(path, "r");
    if (f == NULL) {
        initSecurity();
        return true;
    }

    int hashing = 0, enkripsi = 0;

    if (fscanf(f, "HASHING=%d\n", &hashing) != 1) {
        fclose(f);
        initSecurity();
        return false;
    }
    if (fscanf(f, "ENCRYPTION=%d\n", &enkripsi) != 1) {
        fclose(f);
        initSecurity();
        return false;
    }

    fclose(f);

    if (hashing == 1) {
        hashingEnabled = 1;
    }
    else {
        hashingEnabled = 0;
    }

    if (enkripsi == 1) {
        encryptEnabled = 1;
    }
    else {
        encryptEnabled = 0;
    }

    return true;
}

boolean saveSecurityMetadata(const char* folder) {
    char path[256];
    snprintf(path, sizeof(path), "config/%s/security.cfg", folder);

    FILE *f = fopen(path, "w");
    if (f == NULL) {
        return false;
    }

    if (hashingEnabled == 1) {
        fprintf(f, "HASHING=%d\n", 1);
    }
    else {
        fprintf(f, "HASHING=%d\n", 0);
    }

    if (encryptEnabled == 1) {
        fprintf(f, "ENCRYPTION=%d\n", 1);
    }
    else {
        fprintf(f, "ENCRYPTION=%d\n", 0);
    }

    fclose(f);
    return true;
}