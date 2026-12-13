"""Generate periodic 64 mm finish samples for the original ATAK mount.

BCR is sRGB albedo plus linear roughness. NMO is tangent normal (+X, -Y),
metalness, and AO. Save AO white since the sample does not contain model geometry.
"""
from pathlib import Path

import numpy as np
from PIL import Image


ROOT = Path(__file__).resolve().parents[1] / "Addon" / "ATAK_TEST" / "Assets" / "ATAK" / "ChestMount"
SIZE = 512
SAMPLE_MM = 64
ROW, COL = np.indices((SIZE, SIZE))
FX = np.fft.rfftfreq(SIZE)[None, :]
FY = np.fft.fftfreq(SIZE)[:, None]


def noise(rng, blur_x, blur_y=None):
    """Band-limit periodic white noise in texels."""
    if blur_y is None:
        blur_y = blur_x
    spectrum = np.fft.rfft2(rng.normal(size=ROW.shape))
    smooth = np.exp(-2 * np.pi**2 * ((FX * blur_x)**2 + (FY * blur_y)**2))
    field = np.fft.irfft2(spectrum * smooth, s=ROW.shape)
    return (field - field.mean()) / field.std()


def pebbles(rng, across):
    """Rounded, irregular microscopic cells with contiguous grooves."""
    size = SIZE / across
    offset = rng.uniform(0.08, 0.92, (across, across, 2))
    gx, gy = np.floor(COL / size).astype(int), np.floor(ROW / size).astype(int)
    nearest = np.full(ROW.shape, 9.0)
    second = nearest.copy()
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            neighbor = offset[(gy + dy) % across, (gx + dx) % across]
            sx = gx + dx + neighbor[..., 0] - COL / size
            sy = gy + dy + neighbor[..., 1] - ROW / size
            distance = np.hypot(sx, sy)
            second = np.minimum(second, np.maximum(nearest, distance))
            nearest = np.minimum(nearest, distance)
    return np.tanh((second - nearest) * 3.8)


def scuff_marks(rng, count):
    field = np.zeros(ROW.shape)
    for _ in range(count):
        x, y = rng.integers(0, SIZE, 2)
        theta = rng.uniform(0, np.pi)
        length = rng.uniform(3.0, 12.0)
        width = rng.uniform(0.35, 0.75)
        reach = int(np.ceil(3 * length))
        j, i = np.mgrid[-reach:reach+1, -reach:reach+1]
        tangent = i * np.cos(theta) + j * np.sin(theta)
        cross = -i * np.sin(theta) + j * np.cos(theta)
        mark = np.exp(-0.5 * ((tangent / length)**2 + (cross / width)**2))
        field[(j+y) % SIZE, (i+x) % SIZE] += mark * rng.uniform(.25, .80)
    return np.minimum(field, 1)


def byte(values):
    return np.rint(np.clip(values, 0, 255)).astype(np.uint8)


def write_finish(stem, albedo, tint, roughness, height_mm, metalness):
    rgb = np.asarray(albedo)[None, None, :] + tint[..., None]
    rough = np.clip(roughness, .08, .95)
    bcr = byte(np.dstack((rgb, rough * 255)))
    step = SIZE / (2 * SAMPLE_MM)
    nx = (np.roll(height_mm, 1, 1) - np.roll(height_mm, -1, 1)) * step
    ny = (np.roll(height_mm, 1, 0) - np.roll(height_mm, -1, 0)) * step
    norm = np.sqrt(nx**2 + ny**2 + 1)
    nmo = byte(np.dstack(((nx / norm + 1) * 127.5, (ny / norm + 1) * 127.5,
                          np.broadcast_to(metalness, ROW.shape) * 255, np.full(ROW.shape, 255))))
    for suffix, data in (("BCR", bcr), ("NMO", nmo)):
        file = ROOT / f"ATK_{stem}_{suffix}.png"
        Image.fromarray(data).save(file, compress_level=9)
        assert np.array_equal(np.asarray(Image.open(file)), data)
        print(file.name, "channel ranges", [(int(x.min()), int(x.max())) for x in data.transpose(2, 0, 1)])


def main():
    rng = np.random.default_rng(411)
    mold = pebbles(rng, 80)
    fine = noise(rng, .60)
    field = noise(rng, 13)
    fleck = np.clip(noise(rng, .8) - 1.85, 0, 2.2)
    polish = scuff_marks(rng, 48)
    write_finish("Black", (62, 65, 56), 1.20*field + .7*fine + 2.1*fleck + 2.5*polish,
                 .65 + .036*field + .023*fine - .04*mold - .11*polish,
                 .052*mold + .007*fine + .004*fleck - .012*polish, 0)

    satin = noise(rng, 12, .68)
    rubbed = np.clip(0.40 + .14*noise(rng, 24), 0, 1)
    polish = scuff_marks(rng, 60)
    fine = noise(rng, .7)
    write_finish("Metal", (72, 75, 76), .95*satin + 6*rubbed + 12*polish,
                 .43 - .06*rubbed + .023*satin - .10*polish,
                 .008*satin + .003*fine - .015*polish,
                 np.clip(.74 + .18*rubbed + .13*polish, 0, 1))

    fine = noise(rng, .78)
    texture = pebbles(rng, 124)
    field = noise(rng, 9)
    write_finish("Rubber", (39, 42, 43), .65*field + .58*fine + texture,
                 .77 + .025*field + .018*fine - .025*texture,
                 .022*texture + .006*fine, 0)


if __name__ == "__main__":
    main()

