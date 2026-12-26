# chocodoom-100d

chocolate doom ported to the canon eos 100d (rebel sl1) DSLR as standalone magic lantern `.mo` modules.

## features
- runs as drop-in magic lantern `.mo` modules (no custom `autoexec.bin` replacement needed)
- includes two builds:
  - `cdoom_cl.mo` — full color edition tuned for the 100d digic 5 osd palette, cant really get better colors on this.
  - `cdoom_bw.mo` — 44-shade grayscale edition
- auto-release movement timers tuned for the 100d d-pad
- clean exit back to the magic lantern menu

## installation
1. make sure you have magic lantern installed on your canon eos 100d (firmware 1.0.1).
2. copy `cdoom_cl.mo` and/or `cdoom_bw.mo` into `SD:/ML/MODULES/`.
3. create a `DOOM` folder on the root of your sd card (`SD:/DOOM/`) and place `DOOM1.WAD` (shareware) or `DOOM.WAD` (full version) inside it. if something acts up, change your file name to lowercase, `doom1.wad` (shareware) or `doom.wad` (full)
4. boot your camera, open the magic lantern menu, go to the **modules** tab, and you can either turn one module on or two (side note: the more modules you enable, the longer magic lantern takes to boot!)
5. reboot the camera once, open the magic lantern menu -> **games**, and launch chocolate doom.

## controls (eos 100d)
- **d-pad up / down**: move forward / backward
- **d-pad left / right**: turn left / right
- **magnify (+) / half-shutter (if it works fine on yours)**: toggle 3x longer movement, useful for when you take turns in the game or walk through long corridors.
- **play**: open doors / activate switches (`use`) & confirm in menus (`enter`)
- **set**: fire
- **info**: cycle weapon
- **menu**: exit back to magic lantern/dryos

## credits
- based on [chocolate doom](https://github.com/chocolate-doom/chocolate-doom)
- inspired by the [magic lantern eos 200d chocolate doom port](https://github.com/turtiustrek/magiclantern_doom)
- built for [magic lantern](https://magiclantern.fm)
