(() => {
  const winUrl =
    window.THURMAN_DOWNLOAD_WIN_URL ||
    window.THURMAN_DOWNLOAD_URL ||
    "./downloads/ThurmanPlate-latest-Win-VST3.zip";
  const winLabel =
    window.THURMAN_DOWNLOAD_WIN_LABEL ||
    window.THURMAN_DOWNLOAD_LABEL ||
    "ThurmanPlate-1.0.0-Win-VST3.zip";
  const macUrl =
    window.THURMAN_DOWNLOAD_MAC_URL ||
    "./downloads/ThurmanPlate-latest-macOS.zip";
  const macLabel =
    window.THURMAN_DOWNLOAD_MAC_LABEL ||
    "ThurmanPlate-1.0.0-macOS.zip";

  document.querySelectorAll("[data-download-win], [data-download]").forEach((el) => {
    el.setAttribute("href", winUrl);
    el.setAttribute("download", winLabel);
  });
  document.querySelectorAll("[data-download-mac]").forEach((el) => {
    el.setAttribute("href", macUrl);
    el.setAttribute("download", macLabel);
  });

  const winName = document.getElementById("download-filename-win");
  const macName = document.getElementById("download-filename-mac");
  const legacyName = document.getElementById("download-filename");
  if (winName) winName.textContent = winLabel;
  if (macName) macName.textContent = macLabel + " (AU + VST3)";
  if (legacyName) legacyName.textContent = winLabel;

  // Top-bar CTA: prefer platform guess
  const topCta = document.querySelector(".topbar-cta");
  if (topCta) {
    const isMac = /Mac|iPhone|iPad/.test(navigator.platform) || navigator.userAgent.includes("Mac");
    topCta.setAttribute("href", isMac ? macUrl : winUrl);
    topCta.setAttribute("download", isMac ? macLabel : winLabel);
    topCta.textContent = isMac ? "Download for Mac" : "Download VST3";
  }

  const items = document.querySelectorAll(".cook-item");
  if ("IntersectionObserver" in window) {
    const io = new IntersectionObserver(
      (entries) => {
        entries.forEach((entry) => {
          if (entry.isIntersecting) {
            entry.target.classList.add("is-in");
            io.unobserve(entry.target);
          }
        });
      },
      { threshold: 0.25 }
    );
    items.forEach((item, i) => {
      item.style.transitionDelay = `${i * 90}ms`;
      io.observe(item);
    });
  } else {
    items.forEach((item) => item.classList.add("is-in"));
  }

  document.querySelectorAll(".audio-slot[data-src]").forEach(async (slot) => {
    const src = slot.getAttribute("data-src");
    if (!src) return;

    try {
      const res = await fetch(src, { method: "HEAD" });
      if (!res.ok) return;

      const audio = document.createElement("audio");
      audio.controls = true;
      audio.preload = "none";
      audio.src = src;

      const status = slot.querySelector(".audio-status");
      if (status) status.textContent = "Play demo";
      slot.classList.add("is-ready");
      slot.appendChild(audio);
    } catch {
      // File not present yet
    }
  });
})();
