#pragma once

namespace TupcuOtomasyonu {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;
    using namespace System::IO;
    using namespace System::Globalization;

    public ref class SatisPaneli : public Panel
    {
    private:

        ComboBox^ musteriSec;
        ComboBox^ tupSec;
        NumericUpDown^ adetSec;
        NumericUpDown^ fiyatSec;
        Label^ toplamTutar;

        static String^ Dosya(String^ ad)
        {
            return Path::Combine(
                Path::Combine(
                    Environment::GetFolderPath(
                        Environment::SpecialFolder::LocalApplicationData),
                    L"TupcuOtomasyonu"),
                ad);
        }

        Label^ Yazi(
            String^ metin,
            int x,
            int y,
            int punto,
            bool kalin)
        {
            Label^ l = gcnew Label();

            l->Text = metin;
            l->Location = Point(x, y);
            l->AutoSize = true;
            l->ForeColor = Color::White;

            l->Font = gcnew Drawing::Font(
                L"Segoe UI",
                punto,
                kalin ? FontStyle::Bold : FontStyle::Regular);

            Controls->Add(l);

            return l;
        }

        void TutarHesapla(Object^ sender, EventArgs^ e)
        {
            Decimal t = Decimal::Multiply(
                adetSec->Value,
                fiyatSec->Value);

            toplamTutar->Text =
                t.ToString(L"N2") + L" TL";
        }

        void TurDegisti(Object^ sender, EventArgs^ e)
        {
            StokYenile();
        }

    public:

        static array<String^>^ Kayitlar()

        {
            if (File::Exists(Dosya(L"satislar.txt")))
            {
                return File::ReadAllLines(
                    Dosya(L"satislar.txt"));
            }

            return gcnew array<String^>(0);
        }

        void SatisTiklandi(Object^ sender, EventArgs^ e)
        {
            int i = tupSec->SelectedIndex;

            if (i < 0)
                return;

            String^ yol = Dosya(L"stok.txt");
            String^ eski = nullptr;

            bool yazildi = false;

            try
            {
                if (!File::Exists(yol))
                {
                    MessageBox::Show(
                        L"Stok bulunmuyor.");

                    return;
                }

                eski = File::ReadAllText(yol);

                array<String^>^ satir =
                    File::ReadAllLines(yol);

                if (satir->Length != 3)
                    throw gcnew FormatException();

                array<String^>^ parca =
                    satir[i]->Split(
                        gcnew array<wchar_t>{ L';' });

                if (parca->Length != 2)
                    throw gcnew FormatException();

                int stok = Int32::Parse(parca[0]);

                int adet = Decimal::ToInt32(
                    adetSec->Value);

                Decimal fiyat = Decimal::Parse(
                    parca[1],
                    CultureInfo::InvariantCulture);

                if (stok < adet ||
                    fiyat <= Decimal::Zero)
                {
                    MessageBox::Show(
                        L"Yetersiz stok veya geçersiz fiyat.");

                    return;
                }

                Decimal toplam = Decimal::Multiply(
                    Decimal(adet),
                    fiyat);

                satir[i] =
                    (stok - adet).ToString() +
                    L";" +
                    parca[1];

                String^ kayit =
                    DateTime::Now.ToString(
                        L"yyyy-MM-dd HH:mm:ss",
                        CultureInfo::InvariantCulture) +
                    L";" +
                    musteriSec->Text +
                    L";" +
                    tupSec->Text +
                    L";" +
                    adet.ToString() +
                    L";" +
                    fiyat.ToString(
                        CultureInfo::InvariantCulture) +
                    L";" +
                    toplam.ToString(
                        CultureInfo::InvariantCulture);

                yazildi = true;

                File::WriteAllLines(yol, satir);

                File::AppendAllText(
                    Dosya(L"satislar.txt"),
                    kayit + Environment::NewLine);
            }
            catch (Exception^ ex)
            {
                if (yazildi)
                {
                    try
                    {
                        File::WriteAllText(yol, eski);
                    }
                    catch (Exception^)
                    {
                        MessageBox::Show(
                            L"Stok geri yüklenemedi.");
                    }
                }

                MessageBox::Show(
                    L"Satış kayıt hatası: " +
                    ex->Message);

                return;
            }

            MessageBox::Show(
                L"Satış başarıyla tamamlandı!");

            adetSec->Value = Decimal(1);

            StokYenile();

            SatisTamamlandi(
                this,
                EventArgs::Empty);
        }

    public:

        event EventHandler^ SatisTamamlandi;

        SatisPaneli()
        {
            this->Size = Drawing::Size(550, 340);

            this->BackColor =
                Color::FromArgb(20, 34, 55);

            Yazi(L"Hızlı Satış", 20, 15, 18, true);

            // MUSTERI SECIMI

            Yazi(L"Müşteri", 20, 65, 11, false);

            musteriSec = gcnew ComboBox();

            musteriSec->Location = Point(20, 92);

            musteriSec->Size =
                Drawing::Size(510, 30);

            musteriSec->DropDownStyle =
                ComboBoxStyle::DropDownList;

            musteriSec->Items->Add(
                L"Perakende Müşteri");

            musteriSec->SelectedIndex = 0;

            Controls->Add(musteriSec);

            // TUP TURU SECIMI

            Yazi(L"Tüp Türü", 20, 135, 11, false);

            tupSec = gcnew ComboBox();

            tupSec->Location = Point(20, 162);

            tupSec->Size =
                Drawing::Size(510, 30);

            tupSec->DropDownStyle =
                ComboBoxStyle::DropDownList;

            tupSec->Items->Add(
                L"2 kg Piknik Tüpü");

            tupSec->Items->Add(
                L"12 kg Ev Tüpü");

            tupSec->Items->Add(
                L"45 kg Sanayi Tüpü");

            tupSec->SelectedIndex = 0;

            Controls->Add(tupSec);

            // ADET VE FIYAT

            Yazi(L"Adet", 20, 205, 11, false);

            Yazi(
                L"Birim Fiyat (TL)",
                190, 205, 11, false);

            adetSec = gcnew NumericUpDown();

            adetSec->Location = Point(20, 232);

            adetSec->Size =
                Drawing::Size(150, 30);

            adetSec->Minimum = Decimal(1);

            adetSec->Maximum = Decimal(1000);

            adetSec->Value = Decimal(1);

            Controls->Add(adetSec);

            fiyatSec = gcnew NumericUpDown();

            fiyatSec->Location = Point(190, 232);

            fiyatSec->Size =
                Drawing::Size(150, 30);

            fiyatSec->Maximum = Decimal(1000000);

            fiyatSec->DecimalPlaces = 2;

            fiyatSec->Enabled = false;

            Controls->Add(fiyatSec);

            // TOPLAM TUTAR

            Yazi(
                L"Toplam Tutar",
                365, 205, 11, false);

            toplamTutar = Yazi(
                L"0,00 TL",
                365, 232, 16, true);

            toplamTutar->ForeColor =
                Color::FromArgb(255, 150, 50);

            // SATIS BUTONU

            Button^ b = gcnew Button();

            b->Text = L"SATIŞI TAMAMLA";

            b->Location = Point(20, 280);

            b->Size = Drawing::Size(510, 42);

            b->BackColor =
                Color::FromArgb(255, 122, 24);

            b->ForeColor = Color::White;

            b->FlatStyle = FlatStyle::Flat;

            b->FlatAppearance->BorderSize = 0;

            b->Cursor = Cursors::Hand;

            b->Font = gcnew Drawing::Font(
                L"Segoe UI",
                11,
                FontStyle::Bold);

            Controls->Add(b);

            // OLAY BAGLANTILARI

            adetSec->ValueChanged +=
                gcnew EventHandler(
                    this,
                    &SatisPaneli::TutarHesapla);

            fiyatSec->ValueChanged +=
                gcnew EventHandler(
                    this,
                    &SatisPaneli::TutarHesapla);

            tupSec->SelectedIndexChanged +=
                gcnew EventHandler(
                    this,
                    &SatisPaneli::TurDegisti);

            b->Click +=
                gcnew EventHandler(
                    this,
                    &SatisPaneli::SatisTiklandi);

            StokYenile();
        }

        // STOK VE FIYAT GUNCELLEME

        void StokYenile()
        {
            Decimal f = Decimal::Zero;

            try
            {
                if (File::Exists(Dosya(L"stok.txt")))
                {
                    array<String^>^ s =
                        File::ReadAllLines(
                            Dosya(L"stok.txt"));

                    int i = tupSec->SelectedIndex;

                    if (i >= 0 && i < s->Length)
                    {
                        array<String^>^ p =
                            s[i]->Split(
                                gcnew array<wchar_t>{ L';' });

                        if (p->Length == 2)
                        {
                            f = Decimal::Parse(
                                p[1],
                                CultureInfo::InvariantCulture);
                        }
                    }
                }
            }
            catch (Exception^)
            {
                f = Decimal::Zero;
            }

            if (Decimal::Compare(
                f, Decimal::Zero) < 0)
            {
                f = Decimal::Zero;
            }

            if (Decimal::Compare(
                f, fiyatSec->Maximum) > 0)
            {
                f = fiyatSec->Maximum;
            }

            fiyatSec->Value = f;

            TutarHesapla(nullptr, nullptr);
        }

        // HAFTALIK SATIS VERILERI

        static array<int>^ HaftalikSatis()
        {
            array<int>^ sonuc =
                gcnew array<int>(7);

            try
            {
                for each (String ^ s in Kayitlar())
                {
                    array<String^>^ p =
                        s->Split(
                            gcnew array<wchar_t>{ L';' });

                    DateTime t;
                    int n;

                    if (p->Length == 6 &&
                        DateTime::TryParseExact(
                            p[0],
                            L"yyyy-MM-dd HH:mm:ss",
                            CultureInfo::InvariantCulture,
                            DateTimeStyles::None,
                            t) &&
                        Int32::TryParse(p[3], n))
                    {
                        TimeSpan fark =
                            DateTime::Today - t.Date;

                        int i = 6 - fark.Days;

                        if (i >= 0 && i < 7)
                        {
                            sonuc[i] += n;
                        }
                    }
                }
            }
            catch (Exception^)
            {
            }

            return sonuc;
        }

        // BUGUNKU SATIS SAYISI

        static int BugunkuSatis()
        {
            array<int>^ s = HaftalikSatis();

            return s[6];
        }

        // TOPLAM SATIS TUTARI

        static Decimal ToplamSatis()
        {
            Decimal toplam = Decimal::Zero;

            try
            {
                for each (String ^ s in Kayitlar())
                {
                    array<String^>^ p =
                        s->Split(
                            gcnew array<wchar_t>{ L';' });

                    Decimal d;

                    if (p->Length == 6 &&
                        Decimal::TryParse(
                            p[5],
                            NumberStyles::Number,
                            CultureInfo::InvariantCulture,
                            d))
                    {
                        toplam = Decimal::Add(
                            toplam, d);
                    }
                }
            }
            catch (Exception^)
            {
            }

            return toplam;
        }
    };
}