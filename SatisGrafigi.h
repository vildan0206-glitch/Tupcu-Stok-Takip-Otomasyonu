#pragma once

namespace TupcuOtomasyonu {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;

    public ref class SatisGrafigi : public Panel
    {
    private:

        array<int>^ satislar;
        array<String^>^ gunler;

    public:

        SatisGrafigi()
        {
            this->Size = Drawing::Size(550, 340);
            this->BackColor = Color::FromArgb(20, 34, 55);
            this->DoubleBuffered = true;

            satislar = gcnew array<int>(7);

            gunler = gcnew array<String^>(7);

            for (int i = 0; i < 7; i++)
            {
                gunler[i] = DateTime::Today
                    .AddDays(i - 6).ToString(L"dd.MM");
            }

            this->Paint += gcnew PaintEventHandler(
                this, &SatisGrafigi::GrafikCiz);
        }

        void VerileriGuncelle(array<int>^ yeniVeriler)
        {
            if (yeniVeriler != nullptr &&
                yeniVeriler->Length == 7)
            {
                satislar = yeniVeriler;
                this->Invalidate();
            }
        }

    private:

        void GrafikCiz(Object^ sender, PaintEventArgs^ e)
        {
            Graphics^ g = e->Graphics;

            g->SmoothingMode = SmoothingMode::AntiAlias;

            Drawing::Font^ baslikFont =
                gcnew Drawing::Font(
                    L"Segoe UI", 18, FontStyle::Bold);

            Drawing::Font^ normalFont =
                gcnew Drawing::Font(L"Segoe UI", 10);

            SolidBrush^ beyaz =
                gcnew SolidBrush(Color::White);

            SolidBrush^ gri = gcnew SolidBrush(
                Color::FromArgb(170, 185, 205));

            g->DrawString(
                L"Haftalýk Satýþ Grafiði",
                baslikFont, beyaz, 20, 15);

            g->DrawString(
                L"Son 7 günlük satýþ adedi",
                normalFont, gri, 22, 55);

            int maksimum = 10;

            for (int i = 0; i < 7; i++)
            {
                if (satislar[i] > maksimum)
                    maksimum = satislar[i];
            }

            Pen^ cizgi = gcnew Pen(
                Color::FromArgb(55, 72, 95), 1);

            cizgi->DashStyle = DashStyle::Dash;

            // Yatay grafik cizgileri

            for (int i = 0; i <= 5; i++)
            {
                int y = 95 + i * 36;

                g->DrawLine(cizgi, 50, y, 525, y);

                int deger = maksimum -
                    (maksimum * i / 5);

                g->DrawString(
                    deger.ToString(),
                    normalFont, gri, 10, y - 8);
            }

            // Satis sutunlari

            for (int i = 0; i < 7; i++)
            {
                int x = 65 + i * 66;

                int yukseklik = (int)(
                    180.0 * satislar[i] / maksimum);

                if (yukseklik > 0)
                {
                    Rectangle alan = Rectangle(
                        x, 275 - yukseklik,
                        38, yukseklik);

                    LinearGradientBrush^ firca =
                        gcnew LinearGradientBrush(
                            alan,
                            Color::FromArgb(255, 160, 50),
                            Color::FromArgb(220, 85, 15),
                            LinearGradientMode::Vertical);

                    g->FillRectangle(firca, alan);

                    delete firca;
                }

                g->DrawString(
                    satislar[i].ToString(),
                    normalFont, beyaz,
                    x + 8, 252 - yukseklik);

                g->DrawString(
                    gunler[i],
                    normalFont, gri, x - 2, 290);
            }

            delete baslikFont;
            delete normalFont;
            delete beyaz;
            delete gri;
            delete cizgi;
        }
    };
}