// Datos del equipo para las pestañas y el filtro de integrantes.
const integrantes = {
  AN: { nombre: "Ariel" },
  SM: { nombre: "Saúl" },
  AP: { nombre: "Alan" },
};

// Estado compartido de los filtros de evidencias.
let integranteActivo = "AN";
let unidadActiva = "all";

// Función: actualiza el año que aparece en el pie de página.
function actualizarAnio() {
  const year = document.querySelector("#current-year");
  if (year) year.textContent = new Date().getFullYear();
}

// Función: abre o cierra el menú móvil y lo cierra después de navegar.
function configurarMenuMovil() {
  const button = document.querySelector("#menu-toggle");
  const menu = document.querySelector("#menu-links");
  if (!button || !menu) return;

  button.addEventListener("click", () => {
    const isOpen = button.getAttribute("aria-expanded") === "true";
    button.setAttribute("aria-expanded", String(!isOpen));
    menu.classList.toggle("hidden", isOpen);
    menu.classList.toggle("flex", !isOpen);
  });

  menu.querySelectorAll("a").forEach((link) => {
    link.addEventListener("click", () => {
      button.setAttribute("aria-expanded", "false");
      menu.classList.add("hidden");
      menu.classList.remove("flex");
    });
  });
}

// Función: muestra la pestaña y el texto del integrante elegido en una evidencia.
function mostrarVersion(card, codigo) {
  card.dataset.integranteActivo = codigo;

  card.querySelectorAll(".learning-copy").forEach((paragraph) => {
    const visible = paragraph.dataset.person === codigo;
    paragraph.hidden = !visible;
    paragraph.classList.toggle("hidden", !visible);
    paragraph.setAttribute("aria-hidden", String(!visible));
  });

  card.querySelectorAll(".evidence-tab").forEach((tab) => {
    const selected = tab.dataset.person === codigo;
    tab.setAttribute("aria-selected", String(selected));
    tab.tabIndex = selected ? 0 : -1;
    tab.classList.toggle("border-champagne", selected);
    tab.classList.toggle("text-champagne", selected);
    tab.classList.toggle("border-transparent", !selected);
  });
}

// Función: configura pestañas accesibles por clic y por flechas del teclado.
function configurarPestanas() {
  document.querySelectorAll(".evidence-card").forEach((card) => {
    const tabs = [...card.querySelectorAll(".evidence-tab")];
    tabs.forEach((tab, index) => {
      tab.tabIndex = index === 0 ? 0 : -1;
      tab.addEventListener("click", () => {
        integranteActivo = tab.dataset.person;
        mostrarVersion(card, integranteActivo);
        actualizarFiltrosIntegranteVisual();
        actualizarEstadoFiltros();
      });
      tab.addEventListener("keydown", (event) => {
        let next = index;
        if (event.key === "ArrowRight") next = (index + 1) % tabs.length;
        if (event.key === "ArrowLeft") next = (index - 1 + tabs.length) % tabs.length;
        if (event.key === "Home") next = 0;
        if (event.key === "End") next = tabs.length - 1;
        if (next !== index) {
          event.preventDefault();
          tabs[next].focus();
          integranteActivo = tabs[next].dataset.person;
          mostrarVersion(card, integranteActivo);
          actualizarFiltrosIntegranteVisual();
          actualizarEstadoFiltros();
        }
      });
    });
    mostrarVersion(card, "AN");
  });
}

// Función: conserva el aspecto seleccionado de los filtros de integrante.
function actualizarFiltrosIntegranteVisual() {
  document.querySelectorAll(".person-filter").forEach((button) => {
    const selected = button.dataset.personFilter === integranteActivo;
    button.setAttribute("aria-pressed", String(selected));
    button.classList.toggle("border-champagne", selected);
    button.classList.toggle("bg-wine", selected);
    button.classList.toggle("text-ivory", selected);
  });
}

// Función: muestra todas las tarjetas o solo las asignadas a una unidad/proyecto.
function aplicarFiltrosUnidad() {
  document.querySelectorAll(".evidence-card").forEach((card) => {
    const visible = unidadActiva === "all" || card.dataset.unit === unidadActiva;
    card.hidden = !visible;
    card.classList.toggle("hidden", !visible);
  });
  actualizarEstadoFiltros();
}

// Función: configura los botones para filtrar por unidad.
function configurarFiltrosUnidad() {
  document.querySelectorAll(".unit-filter").forEach((button) => {
    button.addEventListener("click", () => {
      unidadActiva = button.dataset.unitFilter;
      document.querySelectorAll(".unit-filter").forEach((item) => {
        const selected = item === button;
        item.setAttribute("aria-pressed", String(selected));
        item.classList.toggle("border-champagne", selected);
        item.classList.toggle("bg-wine", selected);
        item.classList.toggle("text-ivory", selected);
      });
      aplicarFiltrosUnidad();
    });
  });
}

// Función: aplica el filtro por integrante en todas las tarjetas sin perder la versión al elegir Todos.
function configurarFiltroIntegrante() {
  document.querySelectorAll(".person-filter").forEach((button) => {
    button.addEventListener("click", () => {
      const code = button.dataset.personFilter;
      if (code !== "all") {
        integranteActivo = code;
        document.querySelectorAll(".evidence-card").forEach((card) => mostrarVersion(card, code));
      }
      actualizarFiltrosIntegranteVisual();
      actualizarEstadoFiltros();
    });
  });
}

// Función: anuncia el número de evidencias visibles y los filtros activos.
function actualizarEstadoFiltros() {
  const status = document.querySelector("#filter-status");
  if (!status) return;
  const count = [...document.querySelectorAll(".evidence-card")].filter((card) => !card.hidden).length;
  const unit = unidadActiva === "all" ? "todos los proyectos" : unidadActiva;
  status.textContent = `${count} evidencias · vista de ${integrantes[integranteActivo].nombre} · ${unit}.`;
}

// Función: cambia el retrato y su etiqueta según el perfil que se recorre.
function fijarRetratoDePerfil() {
  const portrait = document.querySelector("#pinned-portrait");
  const caption = document.querySelector("#pinned-caption");
  if (!portrait || !("IntersectionObserver" in window)) return;

  const observer = new IntersectionObserver((entries) => {
    entries.forEach((entry) => {
      if (!entry.isIntersecting) return;
      portrait.src = entry.target.dataset.photo;
      portrait.alt = entry.target.dataset.alt;
      if (caption) caption.textContent = entry.target.dataset.caption;
    });
  }, { rootMargin: "-42% 0px -42% 0px" });

  document.querySelectorAll(".profile").forEach((profile) => observer.observe(profile));
}

// Función: revela los títulos al entrar en pantalla y respeta el movimiento reducido.
function revelarTitulos() {
  if (window.matchMedia("(prefers-reduced-motion: reduce)").matches) return;
  if (!("IntersectionObserver" in window)) return;
  const titles = document.querySelectorAll("main section h2");
  titles.forEach((title) => title.classList.add("opacity-0", "transition", "duration-500"));
  const observer = new IntersectionObserver((entries) => {
    entries.forEach((entry) => {
      if (!entry.isIntersecting) return;
      entry.target.classList.remove("opacity-0");
      observer.unobserve(entry.target);
    });
  }, { threshold: 0.15 });
  titles.forEach((title) => observer.observe(title));
}


// Función: filtra la línea de tiempo por época y comunica cuántos hitos quedan visibles.
function configurarFiltroLineaDeTiempo() {
  const botones = [...document.querySelectorAll(".timeline-filter")];
  const hitos = [...document.querySelectorAll(".timeline-item")];
  const estado = document.querySelector("#timeline-status");
  if (!botones.length || !hitos.length) return;

  botones.forEach((boton) => {
    boton.addEventListener("click", () => {
      const epoca = boton.dataset.eraFilter;
      let visibles = 0;
      botones.forEach((item) => {
        const activo = item === boton;
        item.setAttribute("aria-pressed", String(activo));
        item.classList.toggle("bg-wine", activo);
        item.classList.toggle("text-ivory", activo);
      });
      hitos.forEach((hito) => {
        const mostrar = epoca === "all" || hito.dataset.era === epoca;
        hito.hidden = !mostrar;
        hito.classList.toggle("hidden", !mostrar);
        if (mostrar) visibles += 1;
      });
      if (estado) estado.textContent = `${visibles} hitos visibles · ${epoca === "all" ? "toda la historia" : epoca}.`;
    });
  });

  if (estado) estado.textContent = `${hitos.length} hitos · toda la historia.`;
}

// Función: anima cada hito al aparecer en pantalla y respeta la preferencia de movimiento reducido.
function animarLineaDeTiempo() {
  const hitos = [...document.querySelectorAll(".timeline-item")];
  if (!hitos.length || window.matchMedia("(prefers-reduced-motion: reduce)").matches) return;
  if (!("IntersectionObserver" in window)) return;

  hitos.forEach((hito) => hito.classList.add("translate-y-4", "opacity-0"));
  const observer = new IntersectionObserver((entradas) => {
    entradas.forEach((entrada) => {
      if (!entrada.isIntersecting) return;
      entrada.target.classList.remove("translate-y-4", "opacity-0");
      observer.unobserve(entrada.target);
    });
  }, { threshold: 0.18 });
  hitos.forEach((hito) => observer.observe(hito));
}

// Inicio: activa navegación, tarjetas, filtros y elementos dinámicos de la página.
document.addEventListener("DOMContentLoaded", () => {
  actualizarAnio();
  configurarMenuMovil();
  configurarPestanas();
  configurarFiltrosUnidad();
  configurarFiltroIntegrante();
  configurarFiltroLineaDeTiempo();
  animarLineaDeTiempo();
  fijarRetratoDePerfil();
  revelarTitulos();
  aplicarFiltrosUnidad();
});
