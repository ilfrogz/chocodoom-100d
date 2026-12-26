# chocodoom-100d
[![Vibe score](https://isvibecoded.com/api/badge?repo=ilfrogz/chocodoom-100d)](https://isvibecoded.com/ilfrogz/chocodoom-100d)

chocolate doom ported to the canon eos 100d (rebel sl1) DSLR camera as standalone magic lantern `.mo` modules.

<div align="center">
  <a href="https://www.youtube.com/watch?v=l4oaHzyOWMM">
    <img src="https://img.youtube.com/vi/l4oaHzyOWMM/maxresdefault.jpg" alt="Chocolate Doom for the Canon EOS 100D - proof, gameplay and installation tutorial" width="640" />
  </a>
  <p><sub>proof, gameplay and installation in one video (by me, again) on Youtube (<code>l4oaHzyOWMM</code>)</sub></p>
</div>

## features
- runs as drop-in magic lantern `.mo` modules (no custom `autoexec.bin` replacement needed)
- includes two builds:
  - `cdoom_cl.mo` — full color edition tuned for the 100d digic 5 osd palette, cant really get better colors on this
  - `cdoom_bw.mo` — 44-shade grayscale edition
- auto-release movement timers tuned for the 100d d-pad
- clean exit back to the magic lantern menu

## installation
1. make sure you have magic lantern installed on your canon eos 100d (firmware 1.0.1).
2. download `cdoom_cl.mo` and/or `cdoom_bw.mo` from the **releases** section and copy them into `SD:/ML/MODULES/`.
3. create a `DOOM` folder on the root of your sd card (`SD:/DOOM/`) and place `DOOM1.WAD` (shareware) or `DOOM.WAD` (full version) inside it. if something acts up, change your file name to lowercase (`doom1.wad` or `doom.wad`).
4. boot your camera, open the magic lantern menu, go to the **modules** tab, and **only enable one of the two modules** (why only one? check known bugs / limitations) (side note: the more modules you enable, the longer magic lantern takes to boot).
5. reboot the camera once, open the magic lantern menu -> **games**, and launch chocolate doom.

## controls
- **d-pad up / down**: move forward / backward
- **d-pad left / right**: turn left / right
- **magnify (+) / half-shutter** (if it works fine on yours): toggles 4x longer forwards+backwards movement, and 3.5x longer turning, useful for when you take turns in the game or walk through long corridors (i found it useful for the running secret in E1M1).
- **tap display / trash** (if it works fine on yours): open or close the in-game doom menu
- **play**: open doors / activate switches (`use`) & confirm in menus (`enter`)
- **set (center button)**: fire
- **info**: cycle weapon
- **menu**: exit back to magic lantern / dryos

## known bugs / limitations
- **no audio**: the hardware in this camera does not give magic lantern access to the speaker. maybe in a future magic lantern version, no idea.
- **limited color palette (`cdoom_cl.mo`)**: the digic 5 osd bitmap uses an 8-bit hardware palette made for camera menus, so dont expect crazy colors (`cdoom_bw.mo` avoids this by using grayscale).
- **no native key-hold events**: the 100d d-pad does not support key holding inside modules, so movement uses timed auto-release steps with a 4x / 3.5x hold boost toggle on **magnify (+)** / **half-shutter**.
- **minor canon osd overlap**: some background dryos icons or logs may occasionally flicker or show behind doom if the cameras mode dial or any ml/dryos overlay triggers while doom is running. also keep in mind that after viewing or taking a photo and launching doom, the photo will stay visible as the border background behind the 640x400 doom window — so you can use any photo as a nice custom background if you want, i still count this as a bug.
- **activating both modules at the same time**: with b&w and color both on, the color version turns to b&w, no idea how to fix this, magic lantern loads modules alphabetically which leads to b&w colors overriding the digic 5 osd palette.
- **found a bug?**: open up an issue, i will try to fix it as soon as possible

## credits
- based on [chocolate doom](https://github.com/chocolate-doom/chocolate-doom)
- inspired by the [magic lantern eos 200d chocolate doom port](https://github.com/turtiustrek/magiclantern_doom)
- built for [magic lantern](https://magiclantern.fm)
