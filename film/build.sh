#!/bin/sh
# Rebuilds "Shadows of a Thing" (15.5 s, 1080x1080, with sound). Needs gcc, node, python3 + numpy, ffmpeg.
set -e
cd "$(dirname "$0")"
S=${S:-1080}   # frame size
SS=${SS:-4}    # samples per pixel per axis
mkdir -p out && cp r.c vox.js shadow.js snd.py out/ && cd out
node vox.js
gcc -O3 -march=native -ffast-math -fopenmp r.c -o r -lm
X="-c:v libx264 -preset medium -crf 18 -pix_fmt yuv420p"
./r 0 345 "$S" "$SS" | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s "${S}x$S" -framerate 30 -i - $X a.mp4
./r 345 346 "$S" 6 | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s "${S}x$S" -i - -frames:v 1 shadows-film.png
ffmpeg -v error -y -framerate 30 -i shadows-film.png -vf format=yuv420p,loop=-1:1,trim=duration=4 $X c.mp4
printf "file a.mp4\nfile c.mp4\n" > l.txt
python3 snd.py
ffmpeg -v error -y -f concat -safe 0 -i l.txt -i s.wav -map 0:v -map 1:a -c:v copy -c:a aac -b:a 192k -shortest -movflags +faststart shadows-film.mp4
echo "Done: film/out/shadows-film.mp4"
