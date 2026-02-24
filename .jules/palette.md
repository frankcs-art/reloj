## 2025-01-24 - Semantic Buttons and Keyboard Navigation in Watch Face Preview
**Learning:** Using `div` elements for interactive icons prevents keyboard navigation and screen reader accessibility. Switching to `button` elements requires a CSS reset (padding, border, font) to maintain visual design. Additionally, `hover`-only visibility for interactive panels (like `app-selector`) must be supplemented with `:focus-within` to ensure keyboard users can discover and interact with the panel.
**Action:** Always use `<button>` for interactive icons, provide `aria-label`, and ensure container visibility for focused children using `:focus-within`.

## 2025-01-24 - Configuration Safety Net (Reset Button)
**Learning:** In highly customizable interfaces like watch face previews, users are more likely to experiment with extreme configurations if they have a clear "Reset" (Restablecer) safety net. This reduces friction and prevents the "stuck" state where a user can't return to a pleasing theme.
**Action:** Always provide a "Reset to Defaults" option in configuration panels to encourage user exploration.
