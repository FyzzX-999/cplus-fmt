# fmt

Modul pemformatan teks untuk [C+](https://github.com/RydzzKen/Cplus) v0.3: padding string,
format angka, tabel ASCII, dan progress bar CLI. Ditulis dalam C+ murni dan hanya memakai library
standar `math` dan `text`.

## Pasang

```sh
cplus install fmt
```

Lalu pakai seperti modul lain:

```cplus
import "fmt"

print(fmt.pad_left("42", 6, "0"))      # 000042
```

## Penting: semua argumen wajib diisi

Fungsi C+ harus dipanggil dengan jumlah argumen yang sama persis dengan parameternya. Untuk
argumen opsional, kirim `nil` agar memakai nilai default:

```cplus
fmt.pad_right("Nama", 8, nil)          # karakter padding default: spasi
fmt.number(1234567, 0, 0, nil)         # separator ribuan default: ","
fmt.table(rows, ["a", "b"], nil)       # tanpa opsi
```

## Fungsi

### `pad_left(s, width, char)` / `pad_right(s, width, char)` / `pad_center(s, width, char)`

Mengisi `s` dengan `char` (default `" "`) sampai selebar `width`. Jika `s` sudah selebar atau lebih
dari `width`, `s` dikembalikan apa adanya. Pada `pad_center`, sisa padding ganjil jatuh ke kanan.

```cplus
fmt.pad_left("42", 6, "0")             # "000042"
fmt.pad_right("Nama", 8, ".")          # "Nama...."
fmt.pad_center("hi", 6, "*")           # "**hi**"
```

### `number(n, width, precision, sep)`

Memformat angka dengan separator ribuan.

| Parameter | Arti |
|---|---|
| `n` | integer atau float |
| `width` | lebar minimal hasil (rata kanan); `nil` atau `0` = tanpa padding |
| `precision` | jumlah digit desimal; `nil` atau `0` = tanpa desimal |
| `sep` | separator ribuan, default `","`. Jika `"."`, separator desimal menjadi `","` |

```cplus
fmt.number(1234567, 0, 0, nil)         # "1,234,567"
fmt.number(1234.5, 0, 2, nil)          # "1,234.50"
fmt.number(1234.5, 0, 2, ".")          # "1.234,50"
fmt.number(-9876543, 0, 0, nil)        # "-9,876,543"
```

Digit desimal dipotong, bukan dibulatkan.

### `table(rows, headers, opts)`

Menampilkan array dictionary sebagai tabel ASCII dan mengembalikannya sebagai satu string
(baris dipisah `\n`).

- `rows`: `[{"nama": "Ayu", ...}, ...]`
- `headers`: daftar key (`["nama", "umur"]`) atau dictionary `{"key": ..., "label": ...}` untuk
  label yang berbeda dari key. Keduanya bisa dicampur.
- `opts`: `{"border": true/false, "align": "left" | "right" | "center"}`, atau `nil`.

Lebar kolom menyesuaikan isi. Key yang tidak ada di sebuah baris ditampilkan kosong; nilai `0` dan
`false` tetap ditampilkan.

```cplus
print(fmt.table(orang, ["nama", "umur", "kota"], {"border": true}))
```

```
+------+------+---------+
| nama | umur | kota    |
+------+------+---------+
| Ayu  | 16   | Bandung |
| Budi | 0    | Jakarta |
+------+------+---------+
```

Rata kanan dengan label kustom:

```cplus
let kolom = [{"key": "item", "label": "Item"}, {"key": "qty", "label": "Qty"}, {"key": "harga", "label": "Harga"}]
print(fmt.table(belanja, kolom, {"border": true, "align": "right"}))
```

```
+------+-----+-------+
| Item | Qty | Harga |
+------+-----+-------+
| Kopi |   3 | 15000 |
|  Teh |  10 |  8000 |
+------+-----+-------+
```

### `progress(current, total, width, label)`

Mengembalikan string progress bar. `current` dibatasi antara 0 dan `total`; jika `total` tidak
positif, hasilnya 0%.

```cplus
fmt.progress(5, 10, 10, "Unduh")       # "Unduh [█████░░░░░] 50%"
fmt.progress(10, 10, 10, "Selesai")    # "Selesai [██████████] 100%"
```

Gunakan `print` dengan escape ANSI atau cetak ulang baris untuk animasi; modul ini hanya membuat
string-nya.

## Demo

`demo.cp` memperlihatkan semua fungsi:

```sh
mkdir -p modules && cp fmt.cp modules/
cplus demo.cp
```

## Batasan

- Integer C+ 32-bit; `progress` menghitung `current * 100`, jadi nilai sangat besar bisa overflow.
- Panjang string dihitung per byte (`len`), jadi teks dengan karakter non-ASCII (mis. `é`, emoji)
  bisa membuat kolom tabel tidak sejajar.
- Bentuk string untuk float mengikuti `str(...)` bawaan C+; `number` hanya memotong digit desimal.
- Belum ada `join()` bawaan, jadi `table` menyusun baris secara manual.

## Lisensi

MIT, lihat [LICENSE](LICENSE).

