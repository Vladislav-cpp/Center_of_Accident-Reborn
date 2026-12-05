import os
import numpy as np
from PIL import Image, ImageDraw

INPUT_FILES = [
    "PlayOffline.png",
    "PlayOfflineOver.png",
    "PlayOfflinePressed.png",
]

SUFFIX = "_main"       # приставка для перейменованих оригіналів

BLACK_THRESHOLD = 18   # піксель "чорний" (фон), якщо max(R,G,B) <= порога
BBOX_THRESHOLD = 80    # піксель вважається кнопкою, якщо яскравіший за це

PAD_LEFT = 8           # однаковий відступ зліва у всіх зображень
PAD_TOP = 8            # однаковий відступ зверху у всіх зображень
PAD_RIGHT = 0          # мінімальний відступ справа (від найбільшої кнопки)
PAD_BOTTOM = 0         # мінімальний відступ знизу (від найбільшої кнопки)


def make_rgba(img: Image.Image) -> Image.Image:
    """Повертає RGBA-зображення, де чорний фон прозорий."""
    rgba = img.convert("RGBA")
    arr = np.array(rgba)

    # Якщо в файлі вже є справжня прозорість — використовуємо її
    if arr[..., 3].min() < 255:
        return rgba

    # Прибираємо лише чорні області, з'єднані з краєм зображення
    dark = arr[..., :3].max(axis=2) <= BLACK_THRESHOLD
    padded = np.pad(dark, 1, constant_values=True)

    mask = Image.fromarray(np.where(padded, 255, 0).astype(np.uint8), "L")
    ImageDraw.floodfill(mask, (0, 0), 128)

    background = (np.array(mask) == 128)[1:-1, 1:-1]

    arr[..., 3] = np.where(background, 0, 255)
    arr[background, :3] = 0

    return Image.fromarray(arr, "RGBA")


def find_button_bbox(img: Image.Image) -> tuple[int, int, int, int]:
    """Повертає (left, top, right, bottom) самої кнопки, без слабкого свічення."""
    arr = np.asarray(img)
    opaque = arr[..., 3] > 128
    bright = arr[..., :3].max(axis=2) > BBOX_THRESHOLD
    ys, xs = np.where(opaque & bright)
    if len(xs) == 0 or len(ys) == 0:
        raise ValueError("Кнопку не знайдено — зменш BBOX_THRESHOLD.")
    return int(xs.min()), int(ys.min()), int(xs.max()) + 1, int(ys.max()) + 1


def backup_name(path: str) -> str:
    """test.png -> test_main.png"""
    base, ext = os.path.splitext(path)
    return f"{base}{SUFFIX}{ext}"


def main() -> None:
    # 0. Перейменовуємо оригінали: test.png -> test_main.png
    sources = []
    for path in INPUT_FILES:
        new_path = backup_name(path)
        if os.path.exists(new_path):
            # Вже перейменовано раніше (повторний запуск) — беремо готовий _main
            if not os.path.exists(path):
                print(f"Беру наявний {new_path}")
            else:
                print(f"Пропущено: {new_path} вже існує, {path} НЕ чіпаю "
                      f"(видаліть один із файлів, якщо це помилка)")
        else:
            os.rename(path, new_path)
            print(f"Перейменовано: {path} -> {new_path}")
        sources.append(new_path)

    # 1. Знаходимо розмір кожної кнопки
    crops = []
    print("\nРозміри кнопок:")
    for src in sources:
        with Image.open(src) as im:
            img = make_rgba(im)
        crop = img.crop(find_button_bbox(img))
        crops.append(crop)
        print(f"  {src}: {crop.width}x{crop.height}")

    max_w = max(c.width for c in crops)
    max_h = max(c.height for c in crops)
    print(f"\nНайбільша кнопка: {max_w}x{max_h}")

    # 2. Полотно: відступи зліва/зверху + найбільша кнопка + відступи справа/знизу
    canvas_w = PAD_LEFT + max_w + PAD_RIGHT
    canvas_h = PAD_TOP + max_h + PAD_BOTTOM
    print(f"Розмір полотна: {canvas_w}x{canvas_h}")
    print(f"Відступ зліва: {PAD_LEFT}px, зверху: {PAD_TOP}px (однаково в усіх)\n")

    # 3. Зберігаємо результат під початковою назвою
    for crop, out_name in zip(crops, INPUT_FILES):
        x, y = PAD_LEFT, PAD_TOP

        canvas = Image.new("RGBA", (canvas_w, canvas_h), (0, 0, 0, 0))
        canvas.paste(crop, (x, y), crop)
        canvas.save(out_name)

        right = canvas_w - (x + crop.width)
        bottom = canvas_h - (y + crop.height)

        print(
            f"{out_name}: кнопка {crop.width}x{crop.height}, pos=({x}, {y}), "
            f"відступи: зліва={x}, зверху={y}, справа={right}, знизу={bottom}"
        )


if __name__ == "__main__":
    main()