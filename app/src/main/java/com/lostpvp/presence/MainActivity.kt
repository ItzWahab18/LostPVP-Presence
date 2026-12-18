package com.lostpvp.presence

import android.app.Activity
import android.os.Bundle
import android.widget.Button
import android.widget.EditText
import android.widget.LinearLayout
import android.widget.TextView

class MainActivity : Activity() {

    companion object {
        const val APP_ID = 1583478666703413371L

        init {
            System.loadLibrary("lostpvp_native")
        }
    }

    private external fun nativeStart(appId: Long, details: String, state: String)
    private external fun nativeTick()
    private external fun nativeStop()

    @Volatile private var running = false
    private var ticker: Thread? = null

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val pad = (16 * resources.displayMetrics.density).toInt()
        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(pad, pad * 2, pad, pad)
        }

        val status = TextView(this).apply {
            text = "Stopped. Discord app installed + signed in hona chahiye."
            textSize = 16f
        }
        val details = EditText(this).apply { setText("Playing LostPVP") }
        val state = EditText(this).apply { setText("Online") }
        val start = Button(this).apply { text = "Start Presence" }
        val stop = Button(this).apply { text = "Stop Presence" }

        start.setOnClickListener {
            nativeStart(APP_ID, details.text.toString(), state.text.toString())
            if (!running) {
                running = true
                ticker = Thread {
                    while (running) {
                        nativeTick()
                        Thread.sleep(100)
                    }
                }.also { it.start() }
            }
            status.text = "Running"
        }

        stop.setOnClickListener {
            if (running) {
                running = false
                ticker?.join()
                nativeStop()
            }
            status.text = "Stopped"
        }

        root.addView(status)
        root.addView(details)
        root.addView(state)
        root.addView(start)
        root.addView(stop)
        setContentView(root)
    }
}
