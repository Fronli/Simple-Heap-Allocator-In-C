# Fheap — Custom Memory Allocator in C

Fheap adalah proyek allocator sederhana dalam C yang meniru konsep dasar `malloc()` dan `free()`. Memori diperoleh melalui `sbrk()` di Linux, lalu dikelola sendiri menggunakan metadata blok dan linked list.

Proyek ini dibuat untuk mempelajari **heap management, pointer arithmetic, block splitting, dan memory reuse**. Statusnya masih **prototype**; beberapa masalah pengelolaan memori akan diperbaiki.

## Fungsi Utama

- `Fmalloc(size)` — meminta ruang memori untuk data aplikasi.
- `Ffree(ptr)` — menandai blok sebagai kosong agar dapat digunakan kembali.
- `printHeap()` — menampilkan metadata dan alamat blok untuk debugging.

## Contoh Penggunaan

Simpan sebagai `main.c`. Contoh ini mengalokasikan array lima integer, mengisi datanya, lalu melepas alokasi.

```c
#include <stdio.h>
#include "fn_alloc.h"

int main(void)
{
    int *numbers = Fmalloc(5 * sizeof *numbers);
    if (numbers == NULL) {
        return 1;
    }

    for (int i = 0; i < 5; i++) {
        numbers[i] = (i + 1) * 10;
    }

    printf("Isi array: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    Ffree(numbers);
    numbers = NULL;
    return 0;
}
```

Compile dan jalankan di Linux atau WSL dengan GCC:

```bash
gcc main.c Fheap_alloc.c -o main && ./main
```

Output pada demonstrasi:

```text
Isi array: 10 20 30 40 50
```

## Masalah dan Rencana Perbaikan

- [ ] **Alignment dan splitting:** memperbaiki posisi header serta perhitungan kapasitas agar metadata tidak bertumpang tindih dengan data pengguna.
- [ ] **Pencarian dan reuse:** memastikan blok kosong cukup besar dan semua jalur `Fmalloc()` mengembalikan hasil, termasuk saat blok tidak bisa di-split.
- [ ] **Ukuran alokasi:** mengganti pertumbuhan heap tetap 128 byte dengan ukuran yang mencukupi permintaan beserta metadata.
- [ ] **Penanganan error:** memeriksa kegagalan `sbrk()` sebelum mengakses memorinya, menangani `Ffree(NULL)`, serta memvalidasi ukuran dan overflow.
- [ ] **Coalescing:** menambahkan penggabungan blok kosong yang bersebelahan untuk mengurangi fragmentasi.

Allocator saat ini ditujukan untuk satu thread. `Ffree()` belum mengembalikan memori ke OS, dan keberhasilan demo dasar belum menjamin seluruh skenario alokasi aman.


![Heap Allocator Architecture](./assets/malloc.webp)
