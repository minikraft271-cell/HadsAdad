package com.example.hadsadad;

import android.app.Activity;
import android.os.Bundle;
import android.view.View;
import android.widget.Button;
import android.widget.EditText;
import android.widget.TextView;

public class MainActivity extends Activity {

    static {
        System.loadLibrary("hadsadad");
    }

    public native void tanzimMasirVaShoroo(String path);
    public native void shorooAdiJNI(int m);
    public native void shorooSefareshiJNI(int minV, int maxV, int janV);
    public native void baresiHadsJNI(int hads);
    public native String getNatije();
    public native String getGhalb();
    public native String getRecord();

    TextView matnNatije, matnGhalb, matnRecord;
    EditText kadrHads, kadrMin, kadrMax, kadrJan;

    private void updateUI() {
        matnNatije.setText(getNatije());
        matnGhalb.setText(getGhalb());
        matnRecord.setText(getRecord());
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        matnNatije = findViewById(R.id.matn_natije);
        matnGhalb = findViewById(R.id.matn_ghalb);
        matnRecord = findViewById(R.id.matn_record);
        kadrHads = findViewById(R.id.kadr_hads);
        kadrMin = findViewById(R.id.kadr_min);
        kadrMax = findViewById(R.id.kadr_max);
        kadrJan = findViewById(R.id.kadr_jan);

        Button dokmeCheck = findViewById(R.id.dokme_check);
        Button dokme100 = findViewById(R.id.dokme_100);
        Button dokme1000 = findViewById(R.id.dokme_1000);
        Button dokmeSefareshi = findViewById(R.id.dokme_sefareshi);
        Button dokmeKhorooj = findViewById(R.id.dokme_khorooj);

        tanzimMasirVaShoroo(getFilesDir().getAbsolutePath());
        updateUI();

        dokmeCheck.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                String txt = kadrHads.getText().toString().trim();
                if (!txt.isEmpty()) {
                    baresiHadsJNI(Integer.parseInt(txt));
                    updateUI();
                    kadrHads.setText("");
                } else {
                    matnNatije.setText("اول یک عدد در کادر وارد کنید!");
                }
            }
        });

        dokme100.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                shorooAdiJNI(1);
                updateUI();
            }
        });

        dokme1000.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                shorooAdiJNI(2);
                updateUI();
            }
        });

        dokmeSefareshi.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                String sMin = kadrMin.getText().toString().trim();
                String sMax = kadrMax.getText().toString().trim();
                String sJan = kadrJan.getText().toString().trim();
                if (!sMin.isEmpty() && !sMax.isEmpty() && !sJan.isEmpty()) {
                    shorooSefareshiJNI(Integer.parseInt(sMin), Integer.parseInt(sMax), Integer.parseInt(sJan));
                    updateUI();
                } else {
                    matnNatije.setText("لطفاً هر سه کادر سفارشی را پر کنید!");
                }
            }
        });

        dokmeKhorooj.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                finish();
            }
        });
    }
}
