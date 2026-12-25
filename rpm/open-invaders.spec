Name: open-invaders
Version: 0.3
Release: 3
License: GPLv2+ and Giftware and DUMB
Summary: Open Invaders for Sailfish OS
BuildRequires: pkgconfig(sdl2)
BuildRequires: desktop-file-utils
%description
Open Invaders with SDL2 display and audio, Allegro and DUMB.
%prep
%build
make clean-game
make -j4 CFLAGS="-O2" CXXFLAGS="-O2 -Wno-literal-suffix" SDLINC="$(pkg-config --cflags sdl2)" LIBS="$(pkg-config --libs sdl2)"
%install
install -Dm755 open-invaders %{buildroot}/usr/bin/open-invaders
install -Dm644 open-invaders.desktop %{buildroot}/usr/share/applications/open-invaders.desktop
mkdir -p %{buildroot}/usr/share/open-invaders
cp data/*.pcx data/*.wav data/*.mod pad.bmp %{buildroot}/usr/share/open-invaders/
for n in 86 108 128 172; do
 install -Dm644 icons/${n}x${n}/open-invaders.png %{buildroot}/usr/share/icons/hicolor/${n}x${n}/apps/open-invaders.png
done
%files
%license COPYING debian/copyright dumb/licence.txt allegro/docs/src/license._tx
/usr/bin/open-invaders
/usr/share/open-invaders
/usr/share/applications/open-invaders.desktop
/usr/share/icons/hicolor/*/apps/open-invaders.png
