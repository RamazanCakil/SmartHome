özet:
Akıllı ev sistemini c dilinde kodlarık.
struct yapısı, malloc ile alan tahsisi ve pointer kullanımı ile ağaç yapısı oluşturuldu.
kurallar ağaç yapısında  tanımlandı.
yorumlayıcı ile ağaç dalları arasında gezinerek karşılaştırma yapıldı ve şartlar sağlandığında eylem gerçekleştirildi.


1. ast ağaç yapısı için struct tanımları
   Bu bölümde ağaç yapısı için iki farklı struct yapısı tanımlandı.
   ilk yapıda eylem durumları
   ikinci yapıda ise eylemin gerçekleşmesi için oluşması gereken şartları tutacak.
   2. yapı 1. yapıya bağlandı ve sadece 2. yapı ile ikisine de erişilebilir hale getirildi.

2. sahte veriler eklendi.
   Burada sensörden gelecek veri yerine sahte veri ekledik.
   Asıl amacımız sistemin mantığını anlamak olduğundan fazla detaya girmeden kodun genel yapısı için ana şablonu oluşturduk

3. Ağaç yapısını oluşturduk
   kullanıcıdan scripti aldık ve bu kuralları ağaca yerleştirdik.
   kullanıcı scriptini char karakterlere dağıtarak kontrol sağlarık.

4. Yorumlayıcı ile eylemleri gerçekleştirdik.
   yorumlayıcıda pointer ile struct yapılarında oluşturduğumuz ağacın dalları arasında gezindik
   ilk olarak koşulları kontrol ettik devamında da koşul sağlanıyorsa eylemleri gerçekleştirdik

5. main bloğunda fonksiyonları çağırdık
   kullanıcı scriptini girdi ve bu script önce ağaca tanımlandı
   sonrasında ise yorumlayıcı ile verilen sahte veriler aracılığıyla karşılaştırma yapılıp eylem gerçekleştirildi.



son söz
Bu sistem temel anlamda ağaç yapısı ile yorumlayıcı kullanmayı gösteren kodları içerir. Hata kontrolü kodları entegre edilmemiştir. Mantığı anlatmak amacıyla yazılmıştır.



gemini linkleri :
https://gemini.google.com/share/69afae5ad6b9
https://gemini.google.com/share/a85476446884
https://gemini.google.com/share/575050646224
