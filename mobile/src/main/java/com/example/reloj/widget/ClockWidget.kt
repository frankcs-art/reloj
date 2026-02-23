package com.example.reloj.widget

import android.content.Context
import androidx.compose.runtime.Composable
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import androidx.glance.GlanceId
import androidx.glance.GlanceModifier
import androidx.glance.appwidget.GlanceAppWidget
import androidx.glance.appwidget.provideContent
import androidx.glance.background
import androidx.glance.layout.*
import androidx.glance.text.FontWeight
import androidx.glance.text.Text
import androidx.glance.text.TextStyle
import androidx.glance.unit.ColorProvider
import java.time.LocalTime
import java.time.format.DateTimeFormatter

// Optimized: Static UI constants moved to top-level private properties.
// In Glance, provideContent is called whenever the widget needs to be updated.
// Moving these allocations out of the provideContent block avoids redundant
// object creation (DateTimeFormatter, TextStyle, ColorProvider) on every update.
private val TimeFormatter = DateTimeFormatter.ofPattern("HH:mm")
private val BackgroundColor = Color(0xFF0F0C29)
private val AccentColor = Color(0xFF00D2FF)

private val MainTimeStyle = TextStyle(
    color = ColorProvider(Color.White),
    fontSize = 32.sp,
    fontWeight = FontWeight.Bold
)

private val TitleStyle = TextStyle(
    color = ColorProvider(AccentColor),
    fontSize = 10.sp,
    fontWeight = FontWeight.Medium
)

class ClockWidget : GlanceAppWidget() {
    override suspend fun provideGlance(context: Context, id: GlanceId) {
        provideContent {
            val time = LocalTime.now()
            
            Column(
                modifier = GlanceModifier
                    .fillMaxSize()
                    .background(BackgroundColor)
                    .padding(12.dp),
                verticalAlignment = Alignment.Vertical.CenterVertically,
                horizontalAlignment = Alignment.Horizontal.CenterHorizontally
            ) {
                Text(
                    text = time.format(TimeFormatter),
                    style = MainTimeStyle
                )
                Spacer(modifier = GlanceModifier.height(4.dp))
                Text(
                    text = "RELOJ GALÁCTICO",
                    style = TitleStyle
                )
                
                Row(
                    modifier = GlanceModifier.fillMaxWidth().padding(top = 8.dp),
                    horizontalAlignment = Alignment.Horizontal.CenterHorizontally
                ) {
                    Box(
                        modifier = GlanceModifier
                            .height(2.dp)
                            .width(40.dp)
                            .background(AccentColor)
                    ) {}
                }
            }
        }
    }
}
