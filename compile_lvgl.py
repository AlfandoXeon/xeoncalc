import os
import sys
import glob
import subprocess
import concurrent.futures
import time

def main():
    os.makedirs("obj/lvgl", exist_ok=True)
    
    # Exclude unused drivers/libs that require external packages
    excluded_patterns = [
        os.path.join("drivers", "nuttx"),
        os.path.join("drivers", "uefi"),
        os.path.join("drivers", "qnx"),
        os.path.join("drivers", "opengles"),
        os.path.join("drivers", "sdl"),
        os.path.join("drivers", "wayland"),
        os.path.join("drivers", "x11"),
        os.path.join("drivers", "libinput"),
        os.path.join("drivers", "evdev"),
        os.path.join("drivers", "display"),
        os.path.join("libs", "freetype"),
        os.path.join("libs", "tiny_ttf"),
        os.path.join("libs", "rlottie"),
        os.path.join("libs", "ffmpeg"),
        os.path.join("libs", "libpng"),
        os.path.join("libs", "libjpeg_turbo"),
        os.path.join("libs", "tjpgd"),
        os.path.join("libs", "lodepng"),
        os.path.join("libs", "gif"),
        os.path.join("libs", "bmp"),
        os.path.join("others", "vg_lite_tvg"),
        os.path.join("others", "font_manager"),
    ]
    
    all_c_files = []
    for root, _, files in os.walk(os.path.join("lvgl", "src")):
        for f in files:
            if f.endswith(".c"):
                full_path = os.path.join(root, f)
                if not any(ex in full_path for ex in excluded_patterns):
                    all_c_files.append(full_path)
                    
    print(f"[INFO] Found {len(all_c_files)} LVGL source files to compile.")
    gcc = r"D:\Coding\gcc\bin\gcc.exe"
    
    def compile_file(item):
        idx, src = item
        base = os.path.splitext(os.path.basename(src))[0]
        obj = os.path.join("obj", "lvgl", f"lv_{base}_{idx}.o")
        
        # Check if already compiled and up to date
        if os.path.exists(obj) and os.path.getmtime(obj) > os.path.getmtime(src):
            return obj, True
            
        cmd = [
            gcc, "-c", src,
            "-I.", "-Ilvgl", "-DLV_CONF_INCLUDE_SIMPLE",
            "-O2", "-o", obj
        ]
        res = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        if res.returncode != 0:
            print(f"[ERROR] Failed {src}: {res.stderr.decode('utf-8', errors='ignore')}")
            return obj, False
        return obj, True

    start_time = time.time()
    cpu_cores = os.cpu_count() or 8
    print(f"[INFO] Compiling in parallel with {cpu_cores} worker threads...")
    
    items = list(enumerate(all_c_files, 1))
    obj_files = []
    failed = 0
    
    with concurrent.futures.ThreadPoolExecutor(max_workers=cpu_cores * 2) as executor:
        futures = {executor.submit(compile_file, item): item for item in items}
        for future in concurrent.futures.as_completed(futures):
            obj, success = future.result()
            if success:
                obj_files.append(obj)
            else:
                failed += 1
                
    elapsed = time.time() - start_time
    print(f"[INFO] Compiled in {elapsed:.2f} seconds. (Failed: {failed})")
    
    if failed == 0:
        print("[INFO] Creating liblvgl.a archive...")
        ar = r"D:\Coding\gcc\bin\ar.exe"
        cmd = [ar, "rcs", "liblvgl.a"] + obj_files
        res = subprocess.run(cmd)
        if res.returncode == 0:
            sz_mb = os.path.getsize("liblvgl.a") / (1024 * 1024)
            print(f"[SUCCESS] liblvgl.a created successfully! ({sz_mb:.2f} MB)")
        else:
            print("[ERROR] ar failed to create archive.")
            sys.exit(1)
    else:
        print("[ERROR] Some files failed to compile.")
        sys.exit(1)

if __name__ == "__main__":
    main()
