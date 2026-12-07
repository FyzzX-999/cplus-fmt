# fmt.cp - Advanced Formatting Module for C+ Registry
# Compatible with C+ v0.3
# Usage: cplus install fmt

import "math"
import "text"

fn pad_right(s, width, char) {
    let c = char or " "
    let cur_len = len(s)
    if cur_len >= width { return s }
    return s + text.repeat(c, width - cur_len)
}

fn pad_left(s, width, char) {
    let c = char or " "
    let cur_len = len(s)
    if cur_len >= width { return s }
    return text.repeat(c, width - cur_len) + s
}

fn pad_center(s, width, char) {
    let c = char or " "
    let cur_len = len(s)
    if cur_len >= width { return s }
    let left_pad = (width - cur_len) / 2
    let right_pad = width - cur_len - left_pad
    return text.repeat(c, left_pad) + s + text.repeat(c, right_pad)
}

fn number(n, width, precision, sep) {
    # Format angka dengan separator ribuan & desimal
    # n: number/float, width: min lebar output, precision: digit desimal, sep: separator ribuan
    # Separator desimal otomatis: "." (atau "," jika sep == ".")
    # Catatan: digit desimal dipotong (truncate), bukan dibulatkan.

    let prec = precision or 0
    let min_width = width or 0
    let thousand = sep or ","
    let dec_sep = "."
    if thousand == "." { dec_sep = "," }

    let is_neg = n < 0
    let abs_n = math.abs(n)
    let s = str(abs_n)

    # Handle decimal part
    let int_part = s
    let dec_part = ""
    let dot_idx = text.index_of(s, ".")

    if dot_idx != -1 {
        int_part = substr(s, 0, dot_idx)
        dec_part = substr(s, dot_idx + 1, len(s) - dot_idx - 1)
    }

    # Pad/truncate decimal sesuai precision
    if prec > 0 {
        if len(dec_part) < prec {
            dec_part = dec_part + text.repeat("0", prec - len(dec_part))
        } else if len(dec_part) > prec {
            dec_part = substr(dec_part, 0, prec)
        }
    } else {
        dec_part = ""
    }

    # Tambahkan separator ribuan ke integer part (dari kanan)
    let formatted_int = ""
    let count = 0
    let i = len(int_part) - 1
    while i >= 0 {
        if count > 0 and count % 3 == 0 {
            formatted_int = thousand + formatted_int
        }
        formatted_int = substr(int_part, i, 1) + formatted_int
        i = i - 1
        count = count + 1
    }

    # Gabungkan hasil
    let result = formatted_int
    if prec > 0 {
        result = result + dec_sep + dec_part
    }
    if is_neg {
        result = "-" + result
    }

    # Apply width padding jika diperlukan
    if min_width > 0 and len(result) < min_width {
        result = pad_left(result, min_width, " ")
    }

    return result
}

fn table(rows, headers, opts) {
    # Render array of dictionary menjadi tabel ASCII
    # rows: [{"key1": val, ...}, ...]
    # headers: ["key"] atau [{"key": "k", "label": "L"}, ...]
    # opts: {"border": bool, "align": "left"/"right"/"center"}

    let opt = opts or {}
    let border = opt.border or false
    let align = opt.align or "left"

    # Normalize headers ke format [{key, label}]
    let norm_headers = []
    let h_count = len(headers)
    let idx = 0
    while idx < h_count {
        let h = headers[idx]
        if type(h) == "dictionary" {
            push(norm_headers, h)
        } else {
            push(norm_headers, {"key": h, "label": h})
        }
        idx = idx + 1
    }

    # Hitung lebar kolom dinamis berdasarkan header & data
    let col_widths = []
    let nh_count = len(norm_headers)
    let w_idx = 0
    while w_idx < nh_count {
        push(col_widths, len(str(norm_headers[w_idx].label)))
        w_idx = w_idx + 1
    }

    let r_count = len(rows)
    let r_idx = 0
    while r_idx < r_count {
        let row = rows[r_idx]
        let c_idx = 0
        while c_idx < nh_count {
            let key = norm_headers[c_idx].key
            let val = row[key]
            if val == nil { val = "" }
            let val_str = str(val)
            if len(val_str) > col_widths[c_idx] {
                col_widths[c_idx] = len(val_str)
            }
            c_idx = c_idx + 1
        }
        r_idx = r_idx + 1
    }

    # Helper untuk format sel sesuai alignment
    # (nilai 0 dan false tetap ditampilkan; hanya nil yang jadi kosong)
    fn format_cell(val, width, align_mode) {
        let s = ""
        if val != nil { s = str(val) }
        if align_mode == "right" {
            return pad_left(s, width, " ")
        } else if align_mode == "center" {
            return pad_center(s, width, " ")
        } else {
            return pad_right(s, width, " ")
        }
    }

    # Awal baris dan akhir tiap sel (mode border: "| a | b |")
    let line_start = ""
    let cell_end = " "
    if border {
        line_start = "|"
        cell_end = " |"
    }

    # Build baris pemisah border: +----+----+
    let sep_line = "+"
    let sw_idx = 0
    while sw_idx < nh_count {
        sep_line = sep_line + text.repeat("-", col_widths[sw_idx] + 2) + "+"
        sw_idx = sw_idx + 1
    }

    # Build header line
    let header_line = line_start
    let hl_idx = 0
    while hl_idx < nh_count {
        let label = norm_headers[hl_idx].label
        header_line = header_line + " " + format_cell(label, col_widths[hl_idx], align) + cell_end
        hl_idx = hl_idx + 1
    }

    # Kumpulkan semua baris output
    let lines = []

    if border {
        push(lines, sep_line)
        push(lines, header_line)
        push(lines, sep_line)
    } else {
        push(lines, header_line)
    }

    # Build data rows
    let dr_idx = 0
    while dr_idx < r_count {
        let row = rows[dr_idx]
        let row_line = line_start
        let dc_idx = 0
        while dc_idx < nh_count {
            let key = norm_headers[dc_idx].key
            let val = row[key]
            row_line = row_line + " " + format_cell(val, col_widths[dc_idx], align) + cell_end
            dc_idx = dc_idx + 1
        }
        push(lines, row_line)
        dr_idx = dr_idx + 1
    }

    if border {
        push(lines, sep_line)
    }

    # Join lines dengan newline manual (karena join() belum ada di built-in)
    let result = ""
    let l_count = len(lines)
    let l_idx = 0
    while l_idx < l_count {
        if l_idx > 0 {
            result = result + "\n"
        }
        result = result + lines[l_idx]
        l_idx = l_idx + 1
    }

    return result
}

fn progress(current, total, width, label) {
    # Progress bar CLI sederhana
    let pct = 0
    let filled = 0
    if total > 0 {
        let cur = current
        if cur > total { cur = total }
        if cur < 0 { cur = 0 }
        pct = (cur * 100) / total
        filled = (cur * width) / total
    }
    let empty = width - filled
    let bar = text.repeat("█", filled) + text.repeat("░", empty)
    let lbl = label or ""
    return "${lbl} [${bar}] ${pct}%"
}

