#include <stdio.h>
#include <stdint.h>
//word = 16 bits (2 bytes)
//DWORD = 32 bits (4 bytes)
typedef uint32_t DWORD;
typedef uint8_t BYTE;

typedef DWORD FOURCC; //four-character code

typedef FOURCC CKID; //Four cgaracter code that is a chunk identifier
typedef DWORD CKSIZE;

typedef struct { // Chunk structure
    CKID ckID;              // chunk type identifier
    CKSIZE ckSize;          //chunk size field (size of ckData)
    BYTE ckData[];    // chunk data
} CHUNK;



int main(void) {
    FILE *file = fopen("test.wav", "rb");
    if(file == NULL)
    {
        perror("failed to open file");
        return 1;
    }

    CKID currentChunkID;
    fread(&currentChunkID, sizeof(CKID), 1, file);
    printf("%.4s\n", (char*)&currentChunkID);

    CKSIZE currentChunkSize;
    fread(&currentChunkSize, sizeof(CKSIZE), 1, file);
    printf("%u\n", currentChunkSize);
    
    FOURCC formID;
    fread(&formID, sizeof(formID), 1, file);
    printf("%.4s\n", (char*)&formID);

    //CKID currentChunkID;
    fread(&currentChunkID, sizeof(CKID), 1, file);
    printf("%.4s\n", (char*)&currentChunkID);

    fread(&currentChunkSize, sizeof(CKSIZE), 1, file);
    printf("%u\n", currentChunkSize);

    fseek(file, (long) currentChunkSize, SEEK_CUR);

    fread(&currentChunkID, sizeof(CKID), 1, file);
    printf("%.4s\n", (char*)&currentChunkID);

    fread(&currentChunkSize, sizeof(CKSIZE), 1, file);
    printf("%u\n", currentChunkSize);
    fseek(file, (long) currentChunkSize + (currentChunkID%2), SEEK_CUR);

    fread(&currentChunkID, sizeof(CKID), 1, file);
    printf("%.4s\n", (char*)&currentChunkID);

    fread(&currentChunkSize, sizeof(CKSIZE), 1, file);
    printf("%u\n", currentChunkSize);

    fclose(file);


    return 0;
    //
}