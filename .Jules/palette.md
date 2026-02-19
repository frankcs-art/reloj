## 2025-01-24 - Clipboard Feedback Pattern
**Learning:** In technical configuration panels, providing a "Copy" button with immediate visual feedback (changing text and color) significantly improves the developer experience by confirming the action without requiring a separate notification.
**Action:** Use inline state changes (e.g., button text "Copiar" -> "¡Copiado!") for quick clipboard actions to provide low-friction feedback.
## 2025-01-31 - Accessibility & Consistency Sync
**Learning:** When a preview tool diverges from the actual production theme (e.g., mismatched colors or missing fields), it creates friction and distrust. Aligning the previewer's defaults and variables with the source of truth (firmware/config) is a high-impact UX win.
**Action:** Always verify theme constants against the most authoritative source (e.g., Arduino firmware or sample JSON) and ensure accessibility markers like `aria-hidden` are applied to redundant visual elements like SVGs in labeled buttons.
