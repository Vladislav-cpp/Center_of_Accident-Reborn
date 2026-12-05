import os
import sys

import numpy as np
from PIL import Image

# Файли для обрізання. Якщо порожній список, береться кожен .png у поточній папці.
INPUT_FILES = [
    "Settings.png",
    "SettingsOver.png",
    "SettingsPressed.png",
    "PlayOnline.png",
    "PlayOnlineOver.png",
    "PlayOnlinePressed.png",
    "PlayOffline.png",
    "PlayOfflineOver.png",
    "PlayOfflinePressed.png",
]

# Піксель вважається прозорим, якщо alpha <= цього порога.
# 0   = обрізати лише повністю прозорі краї (світіння лишається)
# 250 = обрізати ще й м'яке світіння, лишити тільки тіло кнопки
ALPHA_THRESHOLD = 0

OUT_DIR = "cropped"


def crop_transparent(img: Image.Image) -> tuple[Image.Image, tuple[int, int, int, int]]:
    """Обрізає прозорі краї з усіх боків. Повертає (картинка, (left, top, right, bottom))."""
    rgba = img.convert("RGBA")
    alpha = np.asarray(rgba)[..., 3]

    ys, xs = np.where(alpha > ALPHA_THRESHOLD)
    if len(xs) == 0:
        raise ValueError("Картинка повністю прозора.")

    box = (int(xs.min()), int(ys.min()), int(xs.max()) + 1, int(ys.max()) + 1)
    return rgba.crop(box), box


def main() -> None:
    files = INPUT_FILES or sorted(f for f in os.listdir(".") if f.lower().endswith(".png"))
    os.makedirs(OUT_DIR, exist_ok=True)

    for path in files:
        with Image.open(path) as im:
            orig_w, orig_h = im.size
            cropped, (left, top, right, bottom) = crop_transparent(im)

        out_path = os.path.join(OUT_DIR, os.path.basename(path))
        cropped.save(out_path)

        print(f"{path}: {orig_w}x{orig_h} -> {cropped.width}x{cropped.height}  "
              f"(обрізано: зліва={left}, зверху={top}, "
              f"справа={orig_w - right}, знизу={orig_h - bottom})")

    print(f"\nГотово. Результат у папці '{OUT_DIR}/'.")


if __name__ == "__main__":
    try:
        main()
    except Exception as e:
        print("Помилка:", e)
        sys.exit(1)
