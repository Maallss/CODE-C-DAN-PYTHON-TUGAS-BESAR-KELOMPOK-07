#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>

#define g 9.81
#define maks 10

struct desain {
    float massa;
    float h[9];
    float r1;
    float r2;
};

float hitungep(float m, float h) {
    return m * g * h;
}

float hitungek(float m, float v) {
    return 0.7f * m * v * v;
}

float hitungkecepatan(float hawal, float h) {
    if (h > hawal) {
        return -1.0f;
    }

    return sqrtf((10.0f / 7.0f) * g * (hawal - h));
}

int cekloop(float v, float r) {
    return (v * v >= g * r);
}

int validasidesain(struct desain des) {
    if (des.massa <= 0 || des.r1 <= 0 || des.r2 <= 0) {
        return 0;
    }

    for (int i = 0; i < 9; i++) {
        if (des.h[i] < 0) {
            return 0;
        }
    }

    return 1;
}

int inputdesain(struct desain *des) {
    printf("\nINPUT DESAIN ROLLER COASTER\n");

    printf("Massa kelereng (kg): ");
    if (scanf("%f", &des->massa) != 1) {
        return 0;
    }

    printf("Jari-jari loop 1 (m): ");
    if (scanf("%f", &des->r1) != 1) {
        return 0;
    }

    printf("Jari-jari loop 2 (m): ");
    if (scanf("%f", &des->r2) != 1) {
        return 0;
    }

    printf("\nMasukkan ketinggian setiap titik (m)\n");

    for (int i = 0; i < 9; i++) {
        if (i == 0) {
            printf("P%d - Ketinggian awal: ", i);
        } else if (i == 2) {
            printf("P%d - Puncak loop 1: ", i);
        } else if (i == 5) {
            printf("P%d - Puncak tanjakan: ", i);
        } else if (i == 7) {
            printf("P%d - Puncak loop 2: ", i);
        } else {
            printf("P%d - Ketinggian titik: ", i);
        }

        if (scanf("%f", &des->h[i]) != 1) {
            return 0;
        }
    }

    return validasidesain(*des);
}


int analisisdesain(
    struct desain des,
    int tampilkandetail,
    char alasan[],
    FILE *file_detail,
    int percobaan,
    const char *parameter,
    float nilai_parameter
) {
    int gagal = 0;

    strcpy(alasan, "Desain berhasil melewati seluruh titik");

    if (tampilkandetail) {
        printf("\nHASIL PERHITUNGAN\n");
        printf("Massa kelereng : %.3f kg\n", des.massa);
        printf("Energi awal    : %.4f Joule\n\n", hitungep(des.massa, des.h[0]));
    }

    for (int i = 0; i < 9; i++) {
        float v;
        int tercapai;

        if (i == 0) {
            v = 0.0f;
            tercapai = 1;
        } else if (gagal) {
            v = -2.0f;
            tercapai = 0;
        } else {
            v = hitungkecepatan(des.h[0], des.h[i]);
            tercapai = (v >= 0.0f);
        }

        if (!gagal && i > 0 && v < 0.0f) {
            gagal = 1;
            strcpy(alasan, "Titik lintasan lebih tinggi dari ketinggian awal");
        } else if (!gagal && i == 5 && v == 0.0f) {
            gagal = 1;
            strcpy(alasan, "Gagal di tanjakan: kecepatan kelereng nol sehingga tidak dapat melanjutkan lintasan");
        } else if (!gagal && i > 0 && v == 0.0f) {
            gagal = 1;
            strcpy(alasan, "Kecepatan kelereng nol sehingga tidak dapat melanjutkan lintasan");
        } else if (!gagal && i == 2 && !cekloop(v, des.r1)) {
            gagal = 1;
            strcpy(alasan, "Gagal di loop 1: kecepatan di puncak belum memenuhi syarat kontak");
        } else if (!gagal && i == 7 && !cekloop(v, des.r2)) {
            gagal = 1;
            strcpy(alasan, "Gagal di loop 2: kecepatan di puncak belum memenuhi syarat kontak");
        }

        if (tercapai) {
            float ep = hitungep(des.massa, des.h[i]);
            float ek = hitungek(des.massa, v);

            if (tampilkandetail) {
                printf("P%d | Tinggi: %.2f m | Kecepatan: %.2f m/s | EP: %.4f J | EK: %.4f J\n",
                       i, des.h[i], v, ep, ek);
            }

            if (file_detail != NULL) {
                fprintf(
                    file_detail,
                    "%d,\"%s\",%.3f,P%d,%.4f,%.4f,%.4f,%.4f,1,%d\n",
                    percobaan,
                    parameter,
                    nilai_parameter,
                    i,
                    des.h[i],
                    v,
                    ep,
                    ek,
                    gagal ? 0 : 1
                );
            }
        } else {
            if (tampilkandetail) {
                printf("P%d | Tinggi: %.2f m | Tidak tercapai\n", i, des.h[i]);
            }

            if (file_detail != NULL) {
                fprintf(
                    file_detail,
                    "%d,\"%s\",%.3f,P%d,%.4f,,,,0,0\n",
                    percobaan,
                    parameter,
                    nilai_parameter,
                    i,
                    des.h[i]
                );
            }
        }

        if (gagal && tampilkandetail && i < 8) {
            printf("    Titik berikutnya tidak tercapai karena kegagalan sebelumnya.\n");
        }
    }

    return !gagal;
}


void tesdesain() {
    struct desain des;
    char alasan[200];

    if (!inputdesain(&des)) {
        printf("\nInput tidak valid! Periksa kembali data yang dimasukkan.\n");
        return;
    }

    int hasil = analisisdesain(des, 1, alasan, NULL, 0, "Tes desain", 0.0f);

    printf("\nKESIMPULAN\n");
    if (hasil) {
        printf("DESAIN BERHASIL\n%s\n", alasan);
    } else {
        printf("DESAIN BELUM BERHASIL\nPenyebab: %s\n", alasan);
    }
}


void ubahparameter(struct desain *des, int pilihan, float nilai) {
    switch (pilihan) {
        case 1:
            des->massa = nilai;
            break;
        case 2:
            des->h[0] = nilai;
            break;
        case 3:
            des->h[2] = nilai;
            break;
        case 4:
            des->r1 = nilai;
            break;
        case 5:
            des->h[5] = nilai;
            break;
        case 6:
            des->h[7] = nilai;
            break;
        case 7:
            des->r2 = nilai;
            break;
    }
}

const char *namaparameter(int pilihan) {
    switch (pilihan) {
        case 1:
            return "Massa kelereng (kg)";
        case 2:
            return "Ketinggian awal (m)";
        case 3:
            return "Puncak loop 1 (m)";
        case 4:
            return "Jari-jari loop 1 (m)";
        case 5:
            return "Puncak tanjakan (m)";
        case 6:
            return "Puncak loop 2 (m)";
        case 7:
            return "Jari-jari loop 2 (m)";
        default:
            return "Parameter";
    }
}

void variasiparameter() {
    struct desain dasar, percobaan;
    char alasan[200];
    float nilai[maks];
    int pilihan, metode, jumlah;
    float awal, kenaikan;

    if (!inputdesain(&dasar)) {
        printf("\nInput dasar tidak valid!\n");
        return;
    }

    printf("\nPILIH PARAMETER\n");
    printf("1. Massa kelereng\n");
    printf("2. Ketinggian awal\n");
    printf("3. Ketinggian puncak loop 1\n");
    printf("4. Jari-jari loop 1\n");
    printf("5. Ketinggian puncak tanjakan\n");
    printf("6. Ketinggian puncak loop 2\n");
    printf("7. Jari-jari loop 2\n");
    printf("Pilih parameter: ");
    if (scanf("%d", &pilihan) != 1) {
        return;
    }

    if (pilihan < 1 || pilihan > 7) {
        printf("Pilihan parameter tidak valid!\n");
        return;
    }

    printf("\nPILIH METODE VARIASI\n");
    printf("1. Variasi otomatis (kenaikan tetap)\n");
    printf("2. Input nilai sendiri (manual)\n");
    printf("Pilih metode: ");
    if (scanf("%d", &metode) != 1) {
        return;
    }

    if (metode != 1 && metode != 2) {
        printf("Metode tidak tersedia!\n");
        return;
    }

    if (metode == 1) {
        printf("\nNilai awal: ");
        if (scanf("%f", &awal) != 1) {
            return;
        }

        printf("Kenaikan setiap percobaan: ");
        if (scanf("%f", &kenaikan) != 1) {
            return;
        }

        printf("Jumlah percobaan (maksimal %d): ", maks);
        if (scanf("%d", &jumlah) != 1) {
            return;
        }

        if (jumlah < 1 || jumlah > maks) {
            printf("Jumlah percobaan tidak valid!\n");
            return;
        }

        for (int i = 0; i < jumlah; i++) {
            nilai[i] = awal + i * kenaikan;
        }
    } else {
        printf("\nJumlah percobaan (maksimal %d): ", maks);
        if (scanf("%d", &jumlah) != 1) {
            return;
        }

        if (jumlah < 1 || jumlah > maks) {
            printf("Jumlah percobaan tidak valid!\n");
            return;
        }

        for (int i = 0; i < jumlah; i++) {
            printf("Masukkan nilai percobaan %d: ", i + 1);
            if (scanf("%f", &nilai[i]) != 1) {
                return;
            }
        }
    }

    FILE *file_ringkasan = fopen("hasil_variasi.csv", "w");
    FILE *file_detail = fopen("hasil_perhitungan.csv", "w");

    if (file_ringkasan == NULL || file_detail == NULL) {
        printf("Gagal membuat file CSV. Periksa izin folder.\n");
        if (file_ringkasan != NULL) {
            fclose(file_ringkasan);
        }
        if (file_detail != NULL) {
            fclose(file_detail);
        }
        return;
    }

    printf("\nFile CSV berhasil dibuka!\n");
    fprintf(file_ringkasan, "percobaan,parameter,nilai,status,alasan\n");
    fprintf(
        file_detail,
        "percobaan,parameter,nilai,titik,tinggi,kecepatan,energi_potensial,energi_kinetik,tercapai,status_desain\n"
    );

    printf("\nHASIL VARIASI\n");
    printf("Mulai menulis data CSV...\n");

    for (int i = 0; i < jumlah; i++) {
        percobaan = dasar;
        ubahparameter(&percobaan, pilihan, nilai[i]);

        printf("\nPercobaan %d | %s: %.3f\n", i + 1, namaparameter(pilihan), nilai[i]);

        if (!validasidesain(percobaan)) {
            strcpy(alasan, "Input parameter tidak valid");
            fprintf(
                file_ringkasan,
                "%d,\"%s\",%.3f,-1,\"%s\"\n",
                i + 1,
                namaparameter(pilihan),
                nilai[i],
                alasan
            );
            printf("INPUT TIDAK VALID\n");
            continue;
        }

        int hasil = analisisdesain(
            percobaan,
            0,
            alasan,
            file_detail,
            i + 1,
            namaparameter(pilihan),
            nilai[i]
        );

        fprintf(
            file_ringkasan,
            "%d,\"%s\",%.3f,%d,\"%s\"\n",
            i + 1,
            namaparameter(pilihan),
            nilai[i],
            hasil,
            alasan
        );

        if (hasil) {
            printf("STATUS: BERHASIL\n");
        } else {
            printf("STATUS: GAGAL\nPenyebab: %s\n", alasan);
        }
    }

    printf("\nProses penulisan CSV selesai!\n");
    fclose(file_ringkasan);
    fclose(file_detail);

    printf("\nData tersimpan di folder yang sama dengan program:\n");
    printf("- hasil_variasi.csv\n");
    printf("- hasil_perhitungan.csv\n");
}


int main() {
    int pilihan;

    do {
        printf("\n====================================\n");
        printf("       SIMULASI ROLLER COASTER\n");
        printf("             DUA LOOP\n");
        printf("====================================\n");
        printf("1. Tes Desain\n");
        printf("2. Variasi Parameter\n");
        printf("3. Keluar\n");
        printf("Pilih menu: ");

        if (scanf("%d", &pilihan) != 1) {
            printf("Input menu tidak valid!\n");
            return 0;
        }

        switch (pilihan) {
            case 1:
                tesdesain();
                break;
            case 2:
                variasiparameter();
                break;
            case 3:
                printf("\nProgram selesai. Terima kasih!\n");
                break;
            default:
                printf("\nPilihan tidak tersedia!\n");
        }
    } while (pilihan != 3);

    return 0;
}