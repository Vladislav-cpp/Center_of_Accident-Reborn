import math
import os

import numpy as np
from PIL import Image, ImageDraw

INPUT_FILES = [
    "PlayOffline.png",
    "PlayOfflineOver.png",
    "PlayOfflinePressed.png",
]

BLACK_THRESHOLD = 18   # піксель "чорний" (фон), якщо max(R,G,B) <= порога
BBOX_THRESHOLD = 80    # піксель вважається кнопкою, якщо яскравіший за це
USE_ALPHA_BBOX = True  # True: bbox по альфа-каналу (враховує темні частини кнопки)
DEBUG_DIR = "debug"    # сюди зберігаються картинки з рамкою знайденої кнопки

EXPORT = True          # зберегти картинки на однаковому полотні
OUT_DIR = "centered"


def make_rgba(img: Image.Image) -> Image.Image:
    """Повертає RGBA-зображення, де чорний фон прозорий."""
    rgba = img.convert("RGBA")
    arr = np.array(rgba)

    if arr[..., 3].min() < 255:
        return rgba

    dark = arr[..., :3].max(axis=2) <= BLACK_THRESHOLD
    padded = np.pad(dark, 1, constant_values=True)

    mask = Image.fromarray(np.where(padded, 255, 0).astype(np.uint8), "L")
    ImageDraw.floodfill(mask, (0, 0), 128)

    background = (np.array(mask) == 128)[1:-1, 1:-1]

    arr[..., 3] = np.where(background, 0, 255)
    arr[background, :3] = 0

    return Image.fromarray(arr, "RGBA")


def find_button_bbox(img: Image.Image) -> tuple[int, int, int, int]:
    """Повертає (left, top, right, bottom) самої кнопки всередині файлу."""
    arr = np.asarray(img)
    opaque = arr[..., 3] > 128
    if USE_ALPHA_BBOX:
        mask = opaque
    else:
        mask = opaque & (arr[..., :3].max(axis=2) > BBOX_THRESHOLD)
    ys, xs = np.where(mask)
    if len(xs) == 0 or len(ys) == 0:
        raise ValueError("Кнопку не знайдено — зменш BBOX_THRESHOLD.")
    return int(xs.min()), int(ys.min()), int(xs.max()) + 1, int(ys.max()) + 1


def round_half_up(v: float) -> int:
    return int(math.floor(v + 0.5))


def main() -> None:
    data = []  # (path, img, left, top, w, h)

    print("Розміри кнопок (видима частина):")
    for path in INPUT_FILES:
        with Image.open(path) as im:
            img = make_rgba(im)
        left, top, right, bottom = find_button_bbox(img)
        w, h = right - left, bottom - top
        data.append((path, img, left, top, w, h))
        print(f"  {path}: {w}x{h}, початок у файлі: ({left}, {top}), файл {img.width}x{img.height}")

        # картинка для перевірки: сіре тло + червона рамка знайденої кнопки
        os.makedirs(DEBUG_DIR, exist_ok=True)
        preview = Image.new("RGBA", img.size, (90, 90, 90, 255))
        preview.alpha_composite(img)
        ImageDraw.Draw(preview).rectangle(
            [left, top, right - 1, bottom - 1], outline=(255, 0, 0, 255), width=2
        )
        preview.save(os.path.join(DEBUG_DIR, os.path.basename(path)))

    max_w = max(d[4] for d in data)
    max_h = max(d[5] for d in data)

    # спільний центр у координатах якоря (якір = лівий верхній кут області)
    cx, cy = max_w / 2, max_h / 2
    print(f"\nСпільна область: {max_w}x{max_h}, спільний центр: ({cx:g}, {cy:g})\n")

    print("Відступи від якоря (куди малювати лівий верхній кут ФАЙЛУ):")
    if os.path.isdir(OUT_DIR) is False and EXPORT:
        os.makedirs(OUT_DIR)

    for path, img, left, top, w, h in data:
        # центр кнопки всередині файлу
        btn_cx = left + w / 2
        btn_cy = top + h / 2

        # точний зсув файлу, щоб центр кнопки став у спільний центр
        off_x = cx - btn_cx
        off_y = cy - btn_cy

        # цілі пікселі для рушія
        ox, oy = round_half_up(off_x), round_half_up(off_y)

        # перевірка: де тепер центр кнопки відносно спільного
        err_x = (ox + btn_cx) - cx
        err_y = (oy + btn_cy) - cy

        # кнопка в області (лівий верхній кут видимої частини)
        inner_x, inner_y = ox + left, oy + top

        print(
            f"  {path}: файл зліва={ox}, зверху={oy}  "
            f"| кнопка в області=({inner_x}, {inner_y})  "
            f"| похибка центру=({err_x:+.1f}, {err_y:+.1f})"
        )

        if inner_x < 0 or inner_y < 0:
            print("    УВАГА: кнопка виходить за ліву/верхню межу!")

        if EXPORT:
            canvas = Image.new("RGBA", (max_w, max_h), (0, 0, 0, 0))
            canvas.paste(img, (ox, oy))
            canvas.save(os.path.join(OUT_DIR, os.path.basename(path)))

    print("\nПохибка ±0.5 px можлива лише коли різниця розмірів непарна — "
          "це межа цілих пікселів.")
    if EXPORT:
        print(f"Картинки на спільному полотні збережено в '{OUT_DIR}/' "
              f"(відступи для них 0, 0).")


if __name__ == "__main__":
    main()